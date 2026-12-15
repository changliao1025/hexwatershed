# HexWatershed — Nested Subbasins in an Endorheic Lake Basin

> Status: **Design note (not yet implemented)**
> Companion to: [`endorheic_lake.md`](./endorheic_lake.md)

---

## 1. Scenario Overview

In an endorheic lake basin (such as Qinghai Lake), multiple independent inflow river networks drain into the same central lake, and **each river network is itself composed of nested, segment-level subbasins** (e.g., HydroBASINS unit catchments):
- **Whole-basin outer divide** encloses the entire endorheic catchment.
- **Inflow-level divides** separate adjacent river networks (e.g., Subbasin 1 / Buha River vs. Subbasins 2, 3, 4).
- **Segment-level nested subbasins** (e.g., `1a`, `1b` → `1c` at a confluence inside Buha River) give each river reach its own subbasin boundary, with burned streams crossing the internal divide at the confluence while hillslopes stay confined to their respective unit catchments.

![Nested Subbasins in Endorheic Lake Basin](nested_subbasin_diagram.svg)

---

## 2. How Current HexWatershed Handles This

1. **Watershed Boundary Burning (`pyflowline`)**:
   - `pyflowline_burn_watershed_boundary()` marks cells overlapping each subbasin polygon's perimeter as `iFlag_watershed_boundary_burned = 1`.
   - Both the outer basin divide, inflow-level divides, and segment-level divides (`1a`/`1b` → `1c`) are marked as ridges.
2. **Depression Filling (`compset_depression.cpp`)**:
   - `priority_flood_depression_filling_endorheic()` seeds from `vCell_lake_boundary` + `vCell_stream` across all inflow networks (including burned stream/riparian cells in `1a`, `1b`, and `1c`).
   - Because `iFlag_watershed_boundary_burned == 1` cells are blocked from expanding into `iFlag_watershed_boundary_burned_neighbor == 0` cells (`compset_depression.cpp:1109-1114`), Priority-Flood stays confined within each subbasin and cannot cross internal divides.
3. **Flow Direction & Confluence Crossing (`compset_direction.cpp`, `compset_run.cpp`)**:
   - Interior hillslope cells skip `iFlag_watershed_boundary_burned_neighbor == 1` (`compset_direction.cpp:236-240`), preventing cross-divide hillslope flow.
   - Burned stream cells (`iFlag_stream_burned == 1`) follow `lCellID_downstream_burned` directly (`compset_direction.cpp:272-305`), allowing `1a` and `1b` streams to cross their segment-level divides into `1c` at the confluence and drain to the shoreline outlet.
   - Note: `compset_define_watershed_boundary()` (`compset_run.cpp:297-326`) traces upstream from each `aBasin[i].lCellID_outlet` and skips cells already claimed (`iFlag_watershed == 1`); if only the 8 lake-shoreline outlets are in `aBasin`, each inflow network delineates its full combined catchment (`1a + 1b + 1c`), whereas if intermediate segment outlets are also listed in `aBasin`, they must be ordered upstream-to-downstream (`1a`, `1b`, then `1c`).

---

## 3. Known Caveat & Future Safeguard

### Shoreline Overlap Conflict
When a subbasin polygon's boundary runs along the **lake shoreline**, `pyflowline_burn_watershed_boundary()` (`Overlaps`) will mark those lake shoreline cells as **both**:
- `iFlag_lake_boundary = 1` (a sink / Priority-Flood seed)
- `iFlag_watershed_boundary_burned = 1` (a ridge)

This creates two issues:
1. `priority_flood_depression_filling_endorheic()` blocks a `iFlag_watershed_boundary_burned == 1` cell from expanding into adjacent interior land cells (`compset_depression.cpp:1109-1114`).
2. `compset_calculate_flow_direction()` prevents interior land cells from draining into a `iFlag_watershed_boundary_burned_neighbor == 1` cell (`compset_direction.cpp:236-240`).

### Required Fix (When Per-Subbasin Boundaries Are Enabled)
Ensure lake cells (`iFlag_lake == 1`) are **never** treated as watershed divide ridges:
- **In `pyflowline_burn_lake_boundary()`**: clear `pCell.iFlag_watershed_boundary_burned = 0` wherever `pCell.iFlag_lake == 1`.
- **In `compset_priority_flood_depression_filling()` (`compset_depression.cpp`)**: clear `vCell_active[idx].iFlag_watershed_boundary_burned = 0` wherever `vCell_active[idx].iFlag_lake == 1` before Priority-Flood and flow-direction calculation.
