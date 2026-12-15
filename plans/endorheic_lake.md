# HexWatershed — Endorheic Lake Support Algorithm Plan

> Status: **Ready for implementation**
> Target directory: `src/` (`parameter.*`, `hexagon.*`, `json/cell.*`, `json/basin.*`, `domain/domain_read.cpp`, `compset/compset_initialize.cpp`, `compset/compset_depression.cpp`, `compset/compset_direction.cpp`, `compset/compset_run.cpp`)

---

## 1. Background & Current Limitations

HexWatershed currently has partial support for endorheic basins via `parameter::iFlag_endorheic_basin` (`src/parameter.h`) and `compset::priority_flood_depression_filling_endorheic()` (`src/compset/compset_depression.cpp`), but it has several critical gaps that prevent general **endorheic lake** support:

1. **No internal sink support in global or mixed exorheic/endorheic domains**
   - In `iFlag_global == 1` or regional runs with `iFlag_force_watershed_boundary == 0`, `compset_priority_flood_depression_filling()` seeds Priority-Flood only from `vCell_boundary` (ocean/domain edges) and/or `vCell_stream`.
   - Any interior depression—including real endorheic lakes (e.g., Caspian Sea, Great Salt Lake, Tibetan Plateau lakes)—is filled up to its spill point and drained to the ocean.
2. **Redundant `iFlag_endorheic_basin` flag with incomplete branches**
   - `parameter::iFlag_endorheic_basin` duplicates what `iFlag_force_watershed_boundary` + `iFlag_endorheic_lake` / lake boundary already express, and its branches in `compset_priority_flood_depression_filling()` (`src/compset/compset_depression.cpp:625-659`) are incomplete (`iFlag_stream_burning_topology == 0` and `iFlag_flowline == 0` are empty). We will remove `iFlag_endorheic_basin` and unify around `iFlag_force_watershed_boundary` + `iFlag_endorheic_lake`.
3. **Flow direction assumes interior cells always have a downslope**
   - In `compset_calculate_flow_direction()` (`src/compset/compset_direction.cpp:352-433`), for unstructured meshes (`eM_hexagon`, `eM_mpas`, `eM_dggrid`), any cell with `nNeighbor_land == nVertex` and `lCellID_lowest == -1` prints `"It should have one downslope!"` and attempts to force a downslope neighbor. An interior endorheic lake cell or terminal sink must be allowed to have `lCellID_downslope_dominant = -1`.
4. **No explicit lake data model**
   - `jsonmodel::cell`, `hexagon`, and `jsonmodel::basin` do not yet carry lake identifiers/flags (e.g., `iFlag_lake`, `lLakeID`, or `iFlag_endorheic`) to distinguish endorheic lake cells from normal land cells or coastal holes.

---

## 2. Conceptual Design: Complete Mesh + Lake Boundary & Flowline Seeding

### Mesh Structure Decision: Complete Mesh Enclosing the Lake
HexWatershed will use a **complete mesh** that encloses the lake (rather than a donut mesh with a hole), with lake cells explicitly flagged:
- **Why complete mesh over donut mesh**:
  1. `compset_obtain_boundary()` treats `nNeighbor_land < nVertex` as domain/ocean boundaries (and ridges when `iFlag_force_watershed_boundary == 1`). Keeping the mesh complete avoids conflating lake shorelines with domain boundaries or ocean coastlines.
  2. Preserves full neighbor connectivity, cell areas (`dArea`), and water-balance accounting over the lake surface.
  3. Matches HexWatershed's existing flag-based design (`iFlag_stream_burned`, `iFlag_watershed_boundary_burned`) and supports future extensions (e.g., lake bathymetry or sill spill-over).

### Core Priority-Flood Strategy: Skip Lake Interior, Seed Lake Boundary + Conceptual Flowlines
This mirrors the existing `vCell_combined` pattern in `compset_priority_flood_depression_filling()`, extended for endorheic lakes:

1. **Lake Cell Roles**:
   - **Lake interior cells** (`iFlag_lake == 1`, not on lake shoreline):
     - Marked `iFlag_depression_filling_treated = 1` *before* Priority-Flood begins, and **not** pushed into `pq`.
     - Priority-Flood **skips** all lake interior cells—it never raises their elevation and never floods across them.
   - **Lake boundary (shoreline) cells** (`iFlag_lake_boundary == 1`):
     - Either provided directly in `*_mesh_info.json` or derived automatically as lake cells (`iFlag_lake == 1`) that have at least one non-lake land neighbor (`iFlag_lake == 0`).
     - Marked `iFlag_depression_filling_treated = 1` and **added to the Priority-Flood seed queue** at their lake elevation.
2. **Combined Seed Queue (`vCell_combined`)**:
   - **Conceptual flowlines (`pyflowline`)**: Burned stream & riparian cells (`vCell_stream = compset_obtain_stream_and_riparian_zone(vCell_active)`), including any conceptual flowlines entering or passing through the lake.
   - **Lake boundary**: `vCell_lake_boundary`.
   - **Domain/mesh boundary (`vCell_boundary`) & Watershed Divide (`iFlag_force_watershed_boundary`)**:
     - `vCell_boundary` is the outer mesh boundary (which may be a buffered mesh larger than the watershed).
     - `iFlag_force_watershed_boundary == 1` indicates that a watershed divide (`iFlag_watershed_boundary_burned == 1`) is provided in `*_mesh_info.json` from `pyflowline`/`pyhexwatershed`.
     - In both cases (`iFlag_force_watershed_boundary == 0` or `1`), `vCell_combined` combines `vCell_boundary` + `vCell_lake_boundary` + `vCell_stream`; when `iFlag_force_watershed_boundary == 1`, the burned `iFlag_watershed_boundary_burned == 1` ridge cells separate the interior lake/watershed catchment from the outer mesh buffer.
   - Deduplicate into `vCell_combined` (just as `seen_cell_ids` already does) and run Priority-Flood outward onto the surrounding land.

3. **In-Lake Flow Direction Policy (No Flow Direction Within Lake)**:
   - Within a lake (`iFlag_lake == 1`), there is **no flow direction** (`lCellID_downslope_dominant = -1`) for non-stream lake cells; inflow terminates at the lake boundary / lake cells.
   - If `pyflowline` provides a conceptual flowline passing into/through the lake (`iFlag_stream_burned == 1`), those burned stream cells retain their `lCellID_downstream_burned` topology.

4. **Lake Surface Elevation Conditioning (Uniform Lake Elevation)**:
   - Raw DEM elevations from `pyhexwatershed` on lake cells (`vCell_lake_boundary` and lake interior) may vary due to DEM noise or partial-cell averaging.
   - If lake boundary elevations differ, Priority-Flood will expand unevenly (popping lower shoreline cells first and potentially raising land cells near higher shoreline cells), and incoming streams may be dammed at high shoreline cells.
   - **Solution**: Before stream burning and Priority-Flood, enforce a uniform lake water-surface elevation $Z_{\text{lake}}$ across all cells of each lake (`lLakeID`):
     - Default: $Z_{\text{lake}} = \min_{c \in \text{lake}} dElevation\_mean(c)$ (and similarly for `dElevation_profile0` when `iFlag_elevation_profile == 1`), or a user-specified lake surface elevation if provided.
     - Using the minimum ensures $Z_{\text{lake}}$ is never higher than adjacent land or incoming rivers, and ensures all `vCell_lake_boundary` seeds enter `pq` at the exact same priority.

### Algorithm Flow & Spatial Interaction Diagrams

![Endorheic Lake Algorithm Diagram](endorheic_lake_diagram.svg)

```mermaid
flowchart TD
    A["Load Mesh & Parameters (iFlag_lake, iFlag_lake_boundary, pyflowline)"] --> B["Stream Burning (burn conceptual flowlines)"]
    B --> C["Pre-mark ALL Lake Cells (iFlag_lake == 1): iFlag_depression_filling_treated = 1"]
    C --> D["Collect Lake Boundary (vCell_lake_boundary) & Stream/Riparian (vCell_stream)"]
    D --> E["Combine Seeds: vCell_combined = vCell_boundary + vCell_lake_boundary + vCell_stream"]
    E --> F{"iFlag_force_watershed_boundary == 1?"}
    F -- "Yes" --> G["Burned iFlag_watershed_boundary_burned == 1 cells enforce divide inside mesh"]
    F -- "No" --> H["Priority-Flood partitions divide naturally from DEM"]
    G --> I["Priority-Flood Outward onto Land (Skips Lake Interior)"]
    H --> I
    I --> J{"Flow Direction per Cell"}
    J -- "Non-stream Lake Cell" --> K["lCellID_downslope_dominant = -1 (No flow direction)"]
    J -- "Burned Stream Cell" --> L["Follow lCellID_downstream_burned"]
    J -- "Land Cell" --> M["Steepest Downslope Neighbor (Drains to Lake Boundary, Stream, or Mesh Boundary)"]
    K --> N["Flow Accumulation & Watershed Delineation"]
    L --> N
    M --> N
```

```mermaid
flowchart LR
    subgraph Lake["Endorheic Lake (Complete Mesh, Skipped by Priority-Flood)"]
        LI["Lake Interior (iFlag_lake == 1): Treated = 1, Not in pq, Downslope = -1"]
        LB["Lake Boundary (iFlag_lake_boundary == 1): Seed in pq, Downslope = -1"]
    end
    CF["Conceptual Flowline (pyflowline): Seed in pq, Follows lCellID_downstream_burned"]
    Land["Surrounding Land Cells: Filled & Adjusted Outward from Seeds"]
    Coast["Outer / Coastal Boundary (vCell_boundary): Seed in pq if Mixed/Global"]

    LB -. "Priority-Flood expands outward" .-> Land
    CF -. "Priority-Flood expands outward" .-> Land
    Coast -. "Priority-Flood expands outward (if Mixed/Global)" .-> Land
    Land -- "Flow drains inward" --> LB
    Land -- "Flow drains inward" --> CF
    CF -- "Stream terminates at lake" --> LB
    Land -- "Flow outside divide" --> Coast
```

---

## 3. Step-by-Step Upgrade Plan

### Step 1: Extend Data Model & Configuration Input
**Files**: `src/parameter.h`, `src/parameter.cpp`, `src/json/cell.h`, `src/json/cell.cpp`, `src/json/basin.h`, `src/json/basin.cpp`, `src/hexagon.h`, `src/hexagon.cpp`, `src/domain/domain_read.cpp`, `src/compset/compset_initialize.cpp`

1. **`parameter`**:
   - Remove `iFlag_endorheic_basin` (superseded by `iFlag_force_watershed_boundary` + `iFlag_endorheic_lake`).
   - Add `iFlag_endorheic_lake` (int/bool, default `0`) to enable internal endorheic lake handling.
   - Read `iFlag_endorheic_lake` in `domain::domain_retrieve_user_input()` and remove `iFlag_endorheic_basin` reading.
2. **`jsonmodel::cell` & `hexagon`**:
   - Add `int iFlag_lake` (default `0`), `int iFlag_lake_boundary` (default `0`), `long lLakeID` (default `-1`), and `int iFlag_endorheic_sink` (default `0`).
   - Deserialize from `*_mesh_info.json` (backward-compatible: default to `0` / `-1` if absent) and copy into `hexagon` in `compset_initialize_model()`.
   - Also honor `iFlag_inactive` if present in `cell` / `hexagon`.
3. **`jsonmodel::basin`**:
   - Add `int iFlag_endorheic` (default `0`) so individual basins in `aBasin` can be marked as endorheic (allowing `lCellID_outlet` to be an interior cell rather than requiring it to lie on `vCell_boundary`).

---

### Step 2: Upgrade Depression Filling (`compset_depression.cpp`)
**Files**: `src/compset/compset_depression.cpp`, `src/compset/compset.h`

1. **Condition Lake Elevations, Skip Lake Interior & Collect Lake Boundary Seeds**:
   - Lake elevation conditioning (uniform $Z_{\text{lake}}$) and lake polygon tagging (`iFlag_lake`, `iFlag_lake_boundary`, `lLakeID`) are performed upstream in Python (`pyflowline` / `pyhexwatershed`) using GDAL/OGR before exporting `*_mesh_info.json`.
   - Add a helper `compset_obtain_lake_boundary(std::vector<hexagon>& vCell_in)`:
     - Collects cells with `iFlag_lake_boundary == 1` (with a fallback: if `iFlag_lake_boundary` is not set, detects `iFlag_lake == 1` cells that have at least one non-lake land neighbor).
   - Pre-mark **all** lake cells (`iFlag_lake == 1`, both interior and boundary) with `iFlag_depression_filling_treated = 1` *before* Priority-Flood starts.
   - Because lake interior cells are marked `iFlag_depression_filling_treated = 1` and are **not** pushed into `pq`, Priority-Flood completely skips the lake interior without modifying lake elevations or flooding across the lake.
2. **Stream Burning for Endorheic Lakes**:
   - Remove the incomplete `iFlag_endorheic_basin` branches in `compset_priority_flood_depression_filling()`.
   - Burn `pyflowline` conceptual flowlines (`compset_stream_burning_with_topology` / `without_topology`), including any conceptual flowlines inside/entering the lake.
   - For endorheic outlets in `aBasin`: remove the requirement that `lCellID_outlet` must be in `vCell_boundary` when `aBasin[i].iFlag_endorheic == 1`.
3. **Combined Priority-Flood Seeding (`vCell_combined`)**:
   - Obtain `vCell_stream = compset_obtain_stream_and_riparian_zone(vCell_active)` (from `pyflowline` conceptual flowlines) and `vCell_lake_boundary = compset_obtain_lake_boundary(vCell_active)`.
   - Combine `vCell_boundary` + `vCell_lake_boundary` + `vCell_stream` (deduplicated via `seen_cell_ids`) into `vCell_combined` and run `priority_flood_depression_filling(vCell_combined)`.
   - When `iFlag_force_watershed_boundary == 1`, the `iFlag_watershed_boundary_burned == 1` cells provided in `*_mesh_info.json` act as internal ridges separating the watershed/lake interior from the outer buffered mesh; when `0`, Priority-Flood partitions the divide naturally from the DEM.
   - **Elevation Profile Consistency**:
     - Ensure `dElevation_profile0` is updated consistently with `dElevation_mean` for all lake-adjacent cells when `iFlag_elevation_profile == 1`.

---

### Step 3: Update Flow Direction (`compset_direction.cpp`)
**File**: `src/compset/compset_direction.cpp`

1. **No Flow Direction Within Lake Cells**:
   - In `compset_calculate_flow_direction()` (both `iFlag_stream_burning_topology == 0` and `== 1` branches):
     - If a cell is a non-stream lake cell (`iFlag_lake == 1 && iFlag_stream_burned == 0`), or an explicit `iFlag_endorheic_sink == 1`:
       - Explicitly set `lCellID_downslope_dominant = -1` (no downslope direction within the lake), `iFlag_outlet = 1` (for lake boundary/sink cells), and compute a fallback `dSlope_max_downslope` / `dDistance_to_downslope` (same convention as coastal outlets).
       - Skip the `"It should have one downslope!"` warning/fixup for these cells.
2. **Preserve Burned Conceptual Flowlines**:
   - If a lake cell is part of a `pyflowline` conceptual flowline (`iFlag_stream_burned == 1` and `lCellID_downstream_burned != -1`), keep its burned downstream direction `lCellID_downstream_burned` as normal.
3. **Prevent Lake-to-Land Outflow**:
   - Ensure non-lake land cells can drain *into* `vCell_lake_boundary` cells, while `vCell_lake_boundary` cells (unless `iFlag_stream_burned == 1`) terminate with `lCellID_downslope_dominant = -1` and never drain back out onto land.

---

### Step 4: Flow Accumulation, Watershed Delineation & Export
**Files**: `src/compset/compset_run.cpp`, `src/watershed.cpp`, `src/compset/compset_export.cpp`

1. **Flow Accumulation (`compset_calculate_flow_accumulation`)**:
   - Because non-stream lake cells have `lCellID_downslope_dominant = -1`, they have no outgoing flow edges and cannot form cycles; flow accumulation from all surrounding land/tributaries terminates cleanly at the lake boundary / stream outlets.
2. **Outlet Detection (`compset_stats_flow_accumulation`)**:
   - Verify how lake boundary / sink outlets (`lCellID_downslope_dominant == -1`) are handled in `compset_stats_flow_accumulation()` so that endorheic lake watersheds/inflow outlets are properly represented (or grouped by `lLakeID` if desired).
3. **Watershed Delineation (`compset_define_watershed_boundary` & `compset_run_watershed`)**:
   - Trace upstream from each outlet (`aBasin`) as usual.
   - Ensure `compset_export_watershed_json()`, `compset_export_domain_json()`, and VTK export (`nBoundary` count of `lCellID_downslope_dominant == -1`) handle lake cells with `lCellID_downslope_dominant = -1` cleanly (VTK already excludes `lCellID_downslope_dominant == -1` from flow-direction polylines).

---

## 4. Verification & Test Plan

Once implemented step-by-step, verify with synthetic and real-world test cases:

1. **Synthetic 1 — Single Interior Pit / Lake in Flat or Sloped Domain (Pure DEM)**:
   - Grid with a central depression lower than the outer boundary, `iFlag_endorheic_lake = 1`, `iFlag_flowline = 0`.
   - Verify: outer cells drain to boundary; cells inside the depression's catchment drain to the lake sink; no depression filling erases the lake; zero flow-accumulation cycles.
2. **Synthetic 2 — Mixed Exorheic + Endorheic Multi-Cell Lake with Stream Burning**:
   - Domain with one coastal river basin and one interior endorheic lake fed by a burned stream network.
   - Verify: both basins delineate separately, `dAccumulation` at the lake sink equals the endorheic catchment area, and no flow leaks across the divide.
3. **Synthetic 3 — Endorheic Lake with Burned Watershed Divide (`iFlag_force_watershed_boundary = 1`, `iFlag_endorheic_lake = 1`)**:
   - Buffered mesh larger than the burned watershed divide (`iFlag_watershed_boundary_burned = 1`): verify interior flow drains into the lake/stream seeds while buffer cells outside the divide drain to the outer mesh boundary.
4. **Regression**:
   - Existing non-endorheic global and local test cases produce identical results when `iFlag_endorheic_lake = 0`.


---

## 5. Upstream `pyflowline` / `pyearthmesh` Compatibility Findings & Checklist

Direct inspection of `/Users/changliao/workspace/python/pyflowline` (`pycase.py`, `basin.py`, `config_manager.py`, `export_mesh.py`) shows:

1. **Mesh Generation & Lake Boundary Config (`pyflowline/config/config_manager.py`, `pycase.py`)**:
   - **Already present**: `aConfig_jigsaw` already defines `iFlag_geom_lake_boundary`, `iFlag_spac_lake_boundary`, `dResolution_lake_boundary`, `sFilename_lake_boundary_vector`, and `sFilename_lake_boundary_raster`.
   - **Gap**: `pyflowline_mesh_generation()` calls `pyearthmesh.meshes.generate_mesh(self, ...)`, and `pyflowline_export_mesh_info_to_json()` writes `self.aCell`, but `pyflowline` does not yet tag `aCell` with `iFlag_lake`, `iFlag_lake_boundary`, or `lLakeID` in `*_mesh_info.json`.
   - **Action**: After `pyflowline_mesh_generation()` (when a lake polygon/boundary vector is provided), tag cells inside each lake polygon with `iFlag_lake = 1`, `lLakeID`, and `iFlag_lake_boundary = 1` (for shoreline cells) before `pyflowline_export_mesh_info_to_json()`.
2. **Conceptual Flowline Topology (`pyflowline/classes/basin.py:535-629`)**:
   - **Critical constraint**: `basin_reconstruct_topological_relationship()` (`intersect_flowline_with_mesh`, `remove_returning_flowline`, `pyrivergraph`, `process_flowline`) currently assumes **one single `pVertex_outlet`** per `pBasin`!
   - **How to handle multiple tributaries entering an endorheic lake**:
     - *Option 1 (Works with current `pyflowline`)*: Define each tributary entering the lake as its own `pBasin` in `aBasin` with its `pVertex_outlet` on the lake shoreline (`iFlag_lake_boundary == 1`).
     - *Option 2 (If modeling the whole lake catchment as one `pBasin`)*: Connect tributaries to a temporary virtual lake-center outlet for `pyflowline` topology reconstruction, then trim/unburn any edges inside `iFlag_lake == 1` (leaving `lCellID_downstream_burned = -1` at the `iFlag_lake_boundary == 1` entry cell) before exporting `*_mesh_info.json`.
3. **Watershed Boundary Burning (`pycase.py:1407-1455`)**:
   - **Already compatible**: `pyflowline_burn_watershed_boundary()` only burns `pBasin.sFilename_watershed_boundary_geojson` (the outer watershed divide) into `iFlag_watershed_boundary_burned = 1`. It will **not** mark the interior lake shoreline as a ridge.
4. **Elevation Assignment & Conditioning (`pyhexwatershed`)**:
   - Using GDAL/OGR + `pRTree_mesh` against `sFilename_lake_boundary_vector`, `pyhexwatershed` (or `pyflowline`) identifies all cells inside each lake polygon (`iFlag_lake = 1`, `lLakeID`, `iFlag_lake_boundary = 1`) and conditions their DEM elevations (`dElevation_mean` and `dElevation_profile0`) to a uniform $Z_{\text{lake}} = \min_{c \in \text{lake}} Z(c)$ before exporting `*_mesh_info.json` to C++ `hexwatershed`.
