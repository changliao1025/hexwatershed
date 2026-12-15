
/**
 * @file depression.h
 * @author Chang Liao (chang.liao@pnnl.gov)
 * @brief The depression header file
 * @version 0.1
 * @date 2019-08-02
 * @citation Liao, C., Tesfa, T., Duan, Z., & Leung, L. R. (2020).
 * Watershed delineation on a hexagonal mesh grid. Environmental Modelling & Software, 104702.
 * https://www.sciencedirect.com/science/article/pii/S1364815219308278
 * @github page https://github.com/changliao1025/hexwatershed
 * @copyright Copyright (c) 2019
 *
 */
#include "./compset.h"

namespace hexwatershed {

/**
 * private functions. check whether there is local depression in the dem or not. in fact, a more rigorous method should
 pass in dem instead of the hexagon vector but because we will not change any member variable here, it should be safe to
 pass in the vector
 * @param vCell_in
 * @return
 */
int compset::compset_check_digital_elevation_model_depression(std::vector<hexagon> vCell_in) {
    int error_code = 1;
    int nNeighbor_land;
    int nVertex;
    long lCellIndex_self, lCellIndex_neighbor;
    float dElevation_min;
    float dElevation_self;
    eMesh_type pMesh_type = this->cParameter.pMesh_type;
    std::vector<long> vNeighbor_land;
    std::vector<long>::iterator iIterator;
    std::vector<float> vElevation_neighbor;
    std::vector<long>::iterator iIterator_neighbor;
    switch (pMesh_type) {
        case eMesh_type::eM_hexagon:
            //#pragma omp parallel for private(lCellIndex_self, iIterator, iNeighbor, vNeighbor_land, \
    dElevation_self, vElevation_neighbor,  \
    lCellID_neighbor, dElevation_min, lCellIndex_neighbor)
            for (lCellIndex_self = 0; lCellIndex_self < vCell_in.size(); lCellIndex_self++) {
                if (error_code == 1) {
                    nNeighbor_land = vCell_in[lCellIndex_self].nNeighbor_land;
                    nVertex = vCell_in[lCellIndex_self].nVertex;
                    if (nNeighbor_land == nVertex) {
                        vNeighbor_land = vCell_in[lCellIndex_self].vNeighbor_land;
                        dElevation_self = vCell_in[lCellIndex_self].dElevation_mean;
                        vElevation_neighbor.clear();
                        for (iIterator_neighbor = vNeighbor_land.begin(); iIterator_neighbor != vNeighbor_land.end();
                             iIterator_neighbor++) {
                            lCellIndex_neighbor = mCellIdToIndex[*iIterator_neighbor];
                            vElevation_neighbor.push_back(vCell_in[lCellIndex_neighbor].dElevation_mean);
                        }
                        // if it is the lowest?
                        dElevation_min = *(std::min_element(vElevation_neighbor.begin(), vElevation_neighbor.end()));
                        if (dElevation_self < dElevation_min) {
                            error_code = 0;
                        }
                    } else {
                        // edge do nothing
                    }
                } else {
                    // continue;
                }
            }
            break;
        case eMesh_type::eM_square:
            for (lCellIndex_self = 0; lCellIndex_self < vCell_in.size(); lCellIndex_self++) {
                if (error_code == 1) {
                    nNeighbor_land = vCell_in[lCellIndex_self].nNeighbor_land;
                    nVertex = vCell_in[lCellIndex_self].nVertex;
                    if (nNeighbor_land == 8)  // we consider the diagonal as neighbors
                    {
                        vNeighbor_land = vCell_in[lCellIndex_self].vNeighbor_land;
                        dElevation_self = vCell_in[lCellIndex_self].dElevation_mean;
                        vElevation_neighbor.clear();
                        for (iIterator_neighbor = vNeighbor_land.begin(); iIterator_neighbor != vNeighbor_land.end();
                             iIterator_neighbor++) {
                            lCellIndex_neighbor = mCellIdToIndex[*iIterator_neighbor];
                            vElevation_neighbor.push_back(vCell_in[lCellIndex_neighbor].dElevation_mean);
                        }
                        // if it is the lowest?
                        dElevation_min = *(std::min_element(vElevation_neighbor.begin(), vElevation_neighbor.end()));
                        if (dElevation_self < dElevation_min) {
                            error_code = 0;
                        }
                    } else {
                        // edge do nothing
                    }
                } else {
                    // continue;
                }
            }
            break;

        case eMesh_type::eM_latlon:
            for (lCellIndex_self = 0; lCellIndex_self < vCell_in.size(); lCellIndex_self++) {
                if (error_code == 1) {
                    nNeighbor_land = vCell_in[lCellIndex_self].nNeighbor_land;
                    nVertex = vCell_in[lCellIndex_self].nVertex;
                    if (nNeighbor_land == 8) {
                        vNeighbor_land = vCell_in[lCellIndex_self].vNeighbor_land;
                        dElevation_self = vCell_in[lCellIndex_self].dElevation_mean;
                        vElevation_neighbor.clear();
                        for (iIterator_neighbor = vNeighbor_land.begin(); iIterator_neighbor != vNeighbor_land.end();
                             iIterator_neighbor++) {
                            lCellIndex_neighbor = mCellIdToIndex[*iIterator_neighbor];
                            vElevation_neighbor.push_back(vCell_in[lCellIndex_neighbor].dElevation_mean);
                        }
                        // if it is the lowest?
                        dElevation_min = *(std::min_element(vElevation_neighbor.begin(), vElevation_neighbor.end()));
                        if (dElevation_self < dElevation_min) {
                            error_code = 0;
                        }
                    } else {
                        // edge do nothing
                    }
                } else {
                    // continue;
                }
            }
            break;

        case eMesh_type::eM_mpas:
            for (lCellIndex_self = 0; lCellIndex_self < vCell_in.size(); lCellIndex_self++) {
                if (error_code == 1) {
                    nNeighbor_land = vCell_in[lCellIndex_self].nNeighbor_land;
                    nVertex = vCell_in[lCellIndex_self].nVertex;
                    if (nNeighbor_land == nVertex) {
                        vNeighbor_land = vCell_in[lCellIndex_self].vNeighbor_land;
                        dElevation_self = vCell_in[lCellIndex_self].dElevation_mean;
                        vElevation_neighbor.clear();
                        for (iIterator_neighbor = vNeighbor_land.begin(); iIterator_neighbor != vNeighbor_land.end();
                             iIterator_neighbor++) {
                            lCellIndex_neighbor = mCellIdToIndex[*iIterator_neighbor];
                            vElevation_neighbor.push_back(vCell_in[lCellIndex_neighbor].dElevation_mean);
                        }
                        // if it is the lowest?
                        dElevation_min = *(std::min_element(vElevation_neighbor.begin(), vElevation_neighbor.end()));
                        if (dElevation_self < dElevation_min) {
                            error_code = 0;
                        }
                    } else {
                        // edge do nothing
                    }
                } else {
                    // continue;
                }
            }
            break;

        case eMesh_type::eM_dggrid:
            for (lCellIndex_self = 0; lCellIndex_self < vCell_in.size(); lCellIndex_self++) {
                if (error_code == 1) {
                    nNeighbor_land = vCell_in[lCellIndex_self].nNeighbor_land;
                    nVertex = vCell_in[lCellIndex_self].nVertex;
                    if (nNeighbor_land == nVertex) {
                        vNeighbor_land = vCell_in[lCellIndex_self].vNeighbor_land;
                        dElevation_self = vCell_in[lCellIndex_self].dElevation_mean;
                        vElevation_neighbor.clear();
                        for (iIterator_neighbor = vNeighbor_land.begin(); iIterator_neighbor != vNeighbor_land.end();
                             iIterator_neighbor++) {
                            lCellIndex_neighbor = mCellIdToIndex[*iIterator_neighbor];
                            vElevation_neighbor.push_back(vCell_in[lCellIndex_neighbor].dElevation_mean);
                        }
                        // if it is the lowest?
                        dElevation_min = *(std::min_element(vElevation_neighbor.begin(), vElevation_neighbor.end()));
                        if (dElevation_self < dElevation_min) {
                            error_code = 0;
                        }
                    } else {
                        // edge do nothing
                    }
                } else {
                    // continue;
                }
            }
            break;

        case eMesh_type::eM_tin:
            for (lCellIndex_self = 0; lCellIndex_self < vCell_in.size(); lCellIndex_self++) {
                if (error_code == 1) {
                    nNeighbor_land = vCell_in[lCellIndex_self].nNeighbor_land;
                    nVertex = vCell_in[lCellIndex_self].nVertex;
                    if (nNeighbor_land == nVertex) {
                        vNeighbor_land = vCell_in[lCellIndex_self].vNeighbor_land;
                        dElevation_self = vCell_in[lCellIndex_self].dElevation_mean;
                        vElevation_neighbor.clear();
                        for (iIterator_neighbor = vNeighbor_land.begin(); iIterator_neighbor != vNeighbor_land.end();
                             iIterator_neighbor++) {
                            lCellIndex_neighbor = mCellIdToIndex[*iIterator_neighbor];
                            vElevation_neighbor.push_back(vCell_in[lCellIndex_neighbor].dElevation_mean);
                        }
                        // if it is the lowest?
                        dElevation_min = *(std::min_element(vElevation_neighbor.begin(), vElevation_neighbor.end()));
                        if (dElevation_self < dElevation_min) {
                            error_code = 0;
                        }
                    } else {
                        // edge do nothing
                    }
                } else {
                    // continue;
                }
            }
            break;

        default:
            // this is likely an error
            break;
    }

    return error_code;
}

/**
 * retrieve the boundary of the grid boundary
 * it is not ordered
 * @param vCell_in :the grid
 * @return
 */
std::vector<hexagon> compset::compset_obtain_boundary(std::vector<hexagon>& vCell_in) {
    int error_code = 1;
    int iFlag_force_watershed_boundary = cParameter.iFlag_force_watershed_boundary;
    eMesh_type pMesh_type = this->cParameter.pMesh_type;
    std::vector<hexagon>::iterator iIterator1;
    std::vector<hexagon> vCell_out;
    switch (pMesh_type) {
        case eMesh_type::eM_hexagon:
            for (iIterator1 = vCell_in.begin(); iIterator1 != vCell_in.end(); iIterator1++) {
                if ((*iIterator1).nNeighbor_land < (*iIterator1).nVertex)  // or vertex
                {
                    if (iFlag_force_watershed_boundary == 1) {
                        (*iIterator1).iFlag_watershed_boundary_burned = 1;
                    } else {
                        (*iIterator1).iFlag_watershed_boundary_burned = 0;
                    }
                    vCell_out.push_back(*iIterator1);
                }
            }
            break;

        case eMesh_type::eM_square:
            for (iIterator1 = vCell_in.begin(); iIterator1 != vCell_in.end(); iIterator1++) {
                if ((*iIterator1).nNeighbor_land < 8)  //
                {
                    if (iFlag_force_watershed_boundary == 1) {
                        (*iIterator1).iFlag_watershed_boundary_burned = 1;
                    } else {
                        (*iIterator1).iFlag_watershed_boundary_burned = 0;
                    }
                    vCell_out.push_back(*iIterator1);
                }
            }
            break;

        case eMesh_type::eM_latlon:
            for (iIterator1 = vCell_in.begin(); iIterator1 != vCell_in.end(); iIterator1++) {
                if ((*iIterator1).nNeighbor_land < 8)  // because the diagonal is counted as neighbors
                {
                    if (iFlag_force_watershed_boundary == 1) {
                        (*iIterator1).iFlag_watershed_boundary_burned = 1;
                    } else {
                        (*iIterator1).iFlag_watershed_boundary_burned = 0;
                    }
                    vCell_out.push_back(*iIterator1);
                }
            }
            break;

        case eMesh_type::eM_mpas:
            for (iIterator1 = vCell_in.begin(); iIterator1 != vCell_in.end(); iIterator1++) {
                if ((*iIterator1).nNeighbor_land < (*iIterator1).nVertex)  // or vertex
                {
                    if (iFlag_force_watershed_boundary == 1) {
                        (*iIterator1).iFlag_watershed_boundary_burned = 1;
                    } else {
                        (*iIterator1).iFlag_watershed_boundary_burned = 0;
                    }
                    vCell_out.push_back(*iIterator1);
                }
            }
            break;

        case eMesh_type::eM_dggrid:
            for (iIterator1 = vCell_in.begin(); iIterator1 != vCell_in.end(); iIterator1++) {
                if ((*iIterator1).nNeighbor_land < (*iIterator1).nVertex)  // or vertex
                {
                    if (iFlag_force_watershed_boundary == 1) {
                        (*iIterator1).iFlag_watershed_boundary_burned = 1;
                    } else {
                        (*iIterator1).iFlag_watershed_boundary_burned = 0;
                    }
                    vCell_out.push_back(*iIterator1);
                }
            }
            break;

        case eMesh_type::eM_tin:
            for (iIterator1 = vCell_in.begin(); iIterator1 != vCell_in.end(); iIterator1++) {
                if ((*iIterator1).nNeighbor_land <
                    3)  // be careful, since we haven't defined the tin neighbor clearly yet
                {
                    if (iFlag_force_watershed_boundary == 1) {
                        (*iIterator1).iFlag_watershed_boundary_burned = 1;
                    } else {
                        (*iIterator1).iFlag_watershed_boundary_burned = 0;
                    }
                    vCell_out.push_back(*iIterator1);
                }
            }
            break;

        default:
            // this is likely an error
            break;
    }

    return vCell_out;
}
/**
 * find the hexagon with the lowest elevation
 * @param vCell_in :the hexagon grid
 * @return
 */
std::array<long, 3> compset::compset_find_lowest_cell_in_priority_queue(const std::vector<hexagon>& vCell_in) {
    if (vCell_in.size() < 2) {
        // something is wrong
        return {0, -1, -1};  // Adjust the default return values according to your requirements
    }
    long lCellID_global = vCell_in[0].lCellID;
    long lCellIndex_active = vCell_in[0].lCellIndex;
    long lCellIndex_boundary = 0;
    float dElevation_lowest = vCell_in[0].dElevation_mean;
    for (size_t i = 1; i < vCell_in.size(); ++i) {
        const auto& current_cell = vCell_in[i];
        if (current_cell.dElevation_mean < dElevation_lowest) {
            dElevation_lowest = current_cell.dElevation_mean;
            lCellID_global = current_cell.lCellID;
            lCellIndex_active = current_cell.lCellIndex;
            lCellIndex_boundary = i;
        }
    }
    return {lCellIndex_boundary, lCellIndex_active, lCellID_global};
}

/**
 * DEM depression filling
 * @return
 */
int compset::compset_priority_flood_depression_filling() {
    int error_code = 1;
    int iFlag_finished = 0;
    int iFlag_global = cParameter.iFlag_global;
    int iFlag_multiple_outlet = cParameter.iFlag_multiple_outlet;
    int iFlag_force_watershed_boundary = cParameter.iFlag_force_watershed_boundary;
    int iFlag_endorheic_basin = cParameter.iFlag_endorheic_basin;
    int iFlag_endorheic_lake = cParameter.iFlag_endorheic_lake;
    int iFlag_flowline = cParameter.iFlag_flowline;
    int iFlag_stream_burning_topology = cParameter.iFlag_stream_burning_topology;
    int iFlag_found;
    long lCellIndex_active;
    long nOutlet = cParameter.nOutlet;
    long lCellID_outlet;
    long lCellIndex_outlet;
    float dBreach_threshold = cParameter.dBreach_threshold;
    float dElevation_mean_center;
    std::array<long, 3> aIndex{};
    std::vector<hexagon> vCell_boundary;
    std::vector<hexagon> vCell_lake_boundary;
    std::vector<hexagon> vCell_boundary_endorheic;
    std::vector<hexagon> vCell_stream;
    std::vector<flowline>::iterator iIterator1;
    std::vector<hexagon>::iterator iIterator;
    std::vector<hexagon>::iterator iIterator_self;

    std::set<long> seen_cell_ids;
    std::vector<hexagon> vCell_combined;

    // reset the watershed boundary flag
    if (iFlag_force_watershed_boundary != 1)  // reset it because the data read in has 1s
    {
        // set all cell's watershed boundary flag as 0
        for (iIterator = vCell_active.begin(); iIterator != vCell_active.end(); iIterator++) {
            lCellIndex_active = (*iIterator).lCellIndex;
            vCell_active[lCellIndex_active].iFlag_watershed_boundary_burned = 0;
        }
    }
    // this call will include all the mesh cell
    // that are on the edges, including holes
    vCell_boundary = compset_obtain_boundary(vCell_active);
    // we need to reset the boundary cell as not watershed bounary because we assume the coastaline cannot be watershed
    // boundary
    if (iFlag_endorheic_lake == 1) {
        for (size_t idx = 0; idx < vCell_active.size(); ++idx) {
            if (vCell_active[idx].iFlag_lake == 1) {
                vCell_active[idx].iFlag_depression_filling_treated = 1;
            }
        }
        vCell_lake_boundary = compset_obtain_lake_boundary(vCell_active);
    }

    if (iFlag_global == 0)  // not global
    {
        if (iFlag_multiple_outlet == 0)  // not multiple outlets
        {
            std::cout << "This is a local simulation." << std::endl;
            // set initial as true for boundary
            if (iFlag_flowline == 1) {
                std::cout << "This is a local simulation with only one outlet." << std::endl;
                // only one outlet is used
                lCellID_outlet = aBasin[0].lCellID_outlet;
                iFlag_found = 0;
                for (iIterator = vCell_boundary.begin(); iIterator != vCell_boundary.end(); iIterator++) {
                    // the outlet must be on the boundary at the beginning
                    if ((*iIterator).lCellID == lCellID_outlet) {
                        lCellIndex_outlet = (*iIterator).lCellIndex;
                        iFlag_found = 1;
                        std::cout << " You have assigned the correct outlet mesh ID!" << std::endl;
                        break;
                    }
                }
                if (iFlag_found == 0 && (iFlag_endorheic_basin == 1 || aBasin[0].iFlag_endorheic == 1)) {
                    auto it_outlet = mCellIdToIndex.find(lCellID_outlet);
                    if (it_outlet != mCellIdToIndex.end()) {
                        lCellIndex_outlet = it_outlet->second;
                        iFlag_found = 1;
                        std::cout << "Assigned interior endorheic outlet mesh ID!" << std::endl;
                    }
                }
                if (iFlag_found == 1) {
                    // set the stream as the lowest if possible
                    aIndex = compset_find_lowest_cell_in_priority_queue(vCell_boundary);
                    lCellIndex_active = aIndex[1];  // local id
                    dElevation_mean_center = vCell_active[lCellIndex_active].dElevation_mean;
                    vCell_priority_flood.push_back(vCell_active[lCellIndex_outlet]);  // for animation only
                    // new simplified approach
                    float dElevation_profile0_lowest = vCell_boundary[0].dElevation_profile0;
                    if (cParameter.iFlag_elevation_profile == 1) {
                        for (size_t i = 1; i < vCell_boundary.size(); ++i) {
                            if (vCell_boundary[i].dElevation_profile0 < dElevation_profile0_lowest) {
                                dElevation_profile0_lowest = vCell_boundary[i].dElevation_profile0;
                            }
                        }
                    }

                    if (iFlag_stream_burning_topology == 0) {
                        // rasterization based stream burning
                        // this will make sure the outlet is the lowest point in the beginning
                        vCell_active[lCellIndex_outlet].dElevation_mean =
                            dElevation_mean_center - 20 * dBreach_threshold;  // deep reduction
                        if (cParameter.iFlag_elevation_profile == 1) {
                            float new_p0 = dElevation_profile0_lowest - 20 * dBreach_threshold;
                            vCell_active[lCellIndex_outlet].update_elevation_profile(new_p0);
                        }
                        // set boundary as treated
                        vCell_active[lCellIndex_outlet].iFlag_depression_filling_treated = 1;
                        compset_stream_burning_without_topology(vCell_active[lCellIndex_outlet].lCellID);
                    } else {
                        // topology based stream burning
                        vCell_active[lCellIndex_outlet].dElevation_mean = dElevation_mean_center - 10;
                        if (cParameter.iFlag_elevation_profile == 1) {
                            float new_p0 = dElevation_profile0_lowest - 10;
                            vCell_active[lCellIndex_outlet].update_elevation_profile(new_p0);
                        }
                        // burn stream first, set flag as well
                        vCell_active[lCellIndex_outlet].iFlag_depression_filling_treated = 1;
                        compset_stream_burning_with_topology(vCell_active[lCellIndex_outlet].lCellID);
                    }

                    if (iFlag_force_watershed_boundary == 1) {
                        // when forcing watershed boundary, boundary cells are ridges (watershed divide),
                        // not sinks! Depression filling must start from the stream network only.
                        for (iIterator = vCell_boundary.begin(); iIterator != vCell_boundary.end(); iIterator++) {
                            lCellIndex_active = (*iIterator).lCellIndex;
                            vCell_active[lCellIndex_active].iFlag_watershed_boundary_burned = 1;
                        }
                        // step 2: find the stream and riparian zone land cell as the starting zone for flood
                        vCell_stream = compset_obtain_stream_and_riparian_zone(vCell_active);
                        for (iIterator = vCell_stream.begin(); iIterator != vCell_stream.end(); iIterator++) {
                            lCellIndex_active = (*iIterator).lCellIndex;
                            vCell_active[lCellIndex_active].iFlag_depression_filling_treated = 1;
                        }
                        // step 3: start the flood algorithm starting ONLY from the stream (plus lake boundary if
                        // enabled)
                        if (iFlag_endorheic_lake == 1 && !vCell_lake_boundary.empty()) {
                            seen_cell_ids.clear();
                            vCell_combined.clear();
                            for (const auto& cell_item : vCell_lake_boundary) {
                                if (seen_cell_ids.insert(cell_item.lCellID).second) {
                                    vCell_combined.push_back(cell_item);
                                }
                            }
                            for (const auto& cell_item : vCell_stream) {
                                if (seen_cell_ids.insert(cell_item.lCellID).second) {
                                    vCell_combined.push_back(cell_item);
                                }
                            }
                            priority_flood_depression_filling_endorheic(vCell_combined);
                        } else {
                            priority_flood_depression_filling_endorheic(vCell_stream);
                        }
                    } else {
                        // a new algorithm will be used from this point
                        // this algorithm should start from the river riparian zone + boundary for the priority flood
                        // algorithm the watershed boundary is already in the cell info step 1: set boundary as
                        // depression treated
                        for (iIterator = vCell_boundary.begin(); iIterator != vCell_boundary.end(); iIterator++) {
                            lCellIndex_active = (*iIterator).lCellIndex;
                            vCell_active[lCellIndex_active].iFlag_depression_filling_treated = 1;
                            if (vCell_active[lCellIndex_active].iFlag_stream_burning_treated != 1) {
                                vCell_priority_flood.push_back(vCell_active[lCellIndex_active]);  // animation
                            }
                        }
                        // step 2: find the stream and riparian zone land cell as the new boundary zone
                        vCell_stream =
                            compset_obtain_stream_and_riparian_zone(vCell_active);  // does include riparian zone
                        for (iIterator = vCell_stream.begin(); iIterator != vCell_stream.end(); iIterator++) {
                            lCellIndex_active = (*iIterator).lCellIndex;
                            vCell_active[lCellIndex_active].iFlag_depression_filling_treated = 1;
                        }
                        // step 3: start the flood algorithm using combined stream and boundary, dont need to add
                        // duplicated cells Add boundary cells first
                        for (const auto& boundary_cell : vCell_boundary) {
                            if (seen_cell_ids.insert(boundary_cell.lCellID).second) {
                                vCell_combined.push_back(boundary_cell);
                            }
                        }
                        // Add stream cells, avoiding duplicates
                        for (const auto& stream_cell : vCell_stream) {
                            if (seen_cell_ids.insert(stream_cell.lCellID).second) {
                                vCell_combined.push_back(stream_cell);
                            }
                        }
                        priority_flood_depression_filling(vCell_combined);
                    }
                }

                else {
                    std::cout << " You failed to assign the correct outlet mesh ID!" << std::endl;
                    error_code = 0;
                    return error_code;
                }
            } else {
                std::cout << "This is a pure elevation based depression filling." << std::endl;
                // pure elevation based, single watershed
                iFlag_finished = compset_check_digital_elevation_model_depression(vCell_active);
                if (iFlag_finished == 1) {
                    // there is no depression at all
                } else {
                    // this is the case if no flowline is provided
                    // set boundary as done first
                    for (iIterator = vCell_boundary.begin(); iIterator != vCell_boundary.end(); iIterator++) {
                        lCellIndex_active = (*iIterator).lCellIndex;
                        vCell_active[lCellIndex_active].iFlag_depression_filling_treated = 1;
                    }
                    priority_flood_depression_filling(vCell_boundary);
                    // check again
                    iFlag_finished = compset_check_digital_elevation_model_depression(vCell_active);

                    if (iFlag_finished != 1) {
                        // something is wrong
                    }
                }
            }

            return error_code;
        } else  // multiple outlets, whether they are provided or model-defined
        {
            std::cout << "This is a regional simulation with multiple outlets" << std::endl;
            if (iFlag_endorheic_basin == 0)  // non endorheic basin
            {
                if (iFlag_flowline == 1)  // with stream burning
                {
                    if (iFlag_stream_burning_topology == 0) {
                        for (int i = 0; i < nOutlet; i++) {
                            lCellID_outlet = aBasin[i].lCellID_outlet;
                            lCellIndex_outlet = mCellIdToIndex[lCellID_outlet];
                            dElevation_mean_center = vCell_active[lCellIndex_outlet].dElevation_mean;
                            // rasterization based stream burning
                            // this will make sure the outlet is the lowest point in the beginning
                            vCell_active[lCellIndex_outlet].dElevation_mean =
                                dElevation_mean_center - 20 * dBreach_threshold;  //    deep reduction
                            // set boundary as treated
                            vCell_active[lCellIndex_outlet].iFlag_depression_filling_treated = 1;
                            compset_stream_burning_without_topology(vCell_active[lCellIndex_outlet].lCellID);
                        }
                    } else  // topology is used
                    {
                        for (int i = 0; i < nOutlet; i++) {
                            // topology based stream burning
                            lCellID_outlet = aBasin[i].lCellID_outlet;
                            lCellIndex_outlet = mCellIdToIndex[lCellID_outlet];
                            dElevation_mean_center = vCell_active[lCellIndex_outlet].dElevation_mean;
                            // burn stream first, set flag as well
                            vCell_active[lCellIndex_outlet].iFlag_depression_filling_treated = 1;
                            compset_stream_burning_with_topology(vCell_active[lCellIndex_outlet].lCellID);
                        }
                    }

                    if (iFlag_force_watershed_boundary != 1) {
                        // set all cell's watershed boundary flag as 0
                        for (iIterator = vCell_active.begin(); iIterator != vCell_active.end(); iIterator++) {
                            lCellIndex_active = (*iIterator).lCellIndex;
                            vCell_active[lCellIndex_active].iFlag_watershed_boundary_burned = 0;
                        }
                    }
                    if (iFlag_force_watershed_boundary == 1 && iFlag_endorheic_lake != 1) {
                        for (iIterator = vCell_boundary.begin(); iIterator != vCell_boundary.end(); iIterator++) {
                            lCellIndex_active = (*iIterator).lCellIndex;
                            vCell_active[lCellIndex_active].iFlag_watershed_boundary_burned = 1;
                        }
                        vCell_stream = compset_obtain_stream_and_riparian_zone(vCell_active);
                        for (iIterator = vCell_stream.begin(); iIterator != vCell_stream.end(); iIterator++) {
                            lCellIndex_active = (*iIterator).lCellIndex;
                            vCell_active[lCellIndex_active].iFlag_depression_filling_treated = 1;
                        }
                        priority_flood_depression_filling_endorheic(vCell_stream);
                    } else {
                        for (iIterator = vCell_boundary.begin(); iIterator != vCell_boundary.end(); iIterator++) {
                            lCellIndex_active = (*iIterator).lCellIndex;
                            if (vCell_active[lCellIndex_active].iFlag_stream_burning_treated != 1) {
                                vCell_priority_flood.push_back(vCell_active[lCellIndex_active]);  // animation
                            }
                            vCell_active[lCellIndex_active].iFlag_depression_filling_treated = 1;
                        }
                        // add all the stream cells to the priority flood queue, again, avoid duplicated cells
                        vCell_stream = compset_obtain_stream_and_riparian_zone(vCell_active);
                        for (iIterator = vCell_stream.begin(); iIterator != vCell_stream.end(); iIterator++) {
                            lCellIndex_active = (*iIterator).lCellIndex;
                            vCell_active[lCellIndex_active].iFlag_depression_filling_treated = 1;
                        }
                        // step 3: start the flood algorithm using combined stream and boundary, dont need to add
                        // duplicated cells Add boundary cells first
                        for (const auto& boundary_cell : vCell_boundary) {
                            if (seen_cell_ids.insert(boundary_cell.lCellID).second) {
                                vCell_combined.push_back(boundary_cell);
                            }
                        }
                        // Add stream cells, avoiding duplicates
                        for (const auto& stream_cell : vCell_stream) {
                            if (seen_cell_ids.insert(stream_cell.lCellID).second) {
                                vCell_combined.push_back(stream_cell);
                            }
                        }
                        // Add lake boundary cells if endorheic lake mode is enabled
                        if (iFlag_endorheic_lake == 1) {
                            for (const auto& lake_cell : vCell_lake_boundary) {
                                if (seen_cell_ids.insert(lake_cell.lCellID).second) {
                                    vCell_combined.push_back(lake_cell);
                                }
                            }
                        }
                        // depression filling  using the new method which support holes in meshes
                        priority_flood_depression_filling(vCell_combined);
                    }
                } else  // pure dem based
                {
                    // the new algorithm that supports holes in meshes
                    for (iIterator = vCell_boundary.begin(); iIterator != vCell_boundary.end(); iIterator++) {
                        lCellIndex_active = (*iIterator).lCellIndex;
                        vCell_active[lCellIndex_active].iFlag_depression_filling_treated = 1;
                    }
                    priority_flood_depression_filling(vCell_boundary);
                }
            } else  // endorheic basin
            {
                if (iFlag_flowline == 1)  // with stream burning
                {
                    if (iFlag_stream_burning_topology == 0) {
                        for (int i = 0; i < nOutlet; i++) {
                            lCellID_outlet = aBasin[i].lCellID_outlet;
                            lCellIndex_outlet = mCellIdToIndex[lCellID_outlet];
                            dElevation_mean_center = vCell_active[lCellIndex_outlet].dElevation_mean;
                            vCell_active[lCellIndex_outlet].dElevation_mean =
                                dElevation_mean_center - 20 * dBreach_threshold;
                            vCell_active[lCellIndex_outlet].iFlag_depression_filling_treated = 1;
                            compset_stream_burning_without_topology(vCell_active[lCellIndex_outlet].lCellID);
                        }
                    } else  // topology is used
                    {
                        for (int i = 0; i < nOutlet; i++) {
                            // topology based stream burning
                            lCellID_outlet = aBasin[i].lCellID_outlet;
                            lCellIndex_outlet = mCellIdToIndex[lCellID_outlet];
                            dElevation_mean_center = vCell_active[lCellIndex_outlet].dElevation_mean;
                            // burn stream first, set flag as well
                            vCell_active[lCellIndex_outlet].iFlag_depression_filling_treated = 1;
                            compset_stream_burning_with_topology(vCell_active[lCellIndex_outlet].lCellID);
                        }
                    }
                    // depression filling, in this case, we actually need to force the basin boundary
                    for (iIterator = vCell_boundary.begin(); iIterator != vCell_boundary.end(); iIterator++) {
                        lCellIndex_active = (*iIterator).lCellIndex;
                        vCell_active[lCellIndex_active].iFlag_watershed_boundary_burned = 1;
                    }
                    // step 2: find the stream as the new boundary zone
                    vCell_stream = compset_obtain_stream_and_riparian_zone(vCell_active);
                    for (iIterator = vCell_stream.begin(); iIterator != vCell_stream.end(); iIterator++) {
                        lCellIndex_active = (*iIterator).lCellIndex;
                        vCell_active[lCellIndex_active].iFlag_depression_filling_treated = 1;
                    }
                    // step 3: start the flood algorithm from lake boundary + stream
                    seen_cell_ids.clear();
                    vCell_combined.clear();
                    if (iFlag_endorheic_lake == 1) {
                        for (const auto& lake_cell : vCell_lake_boundary) {
                            if (seen_cell_ids.insert(lake_cell.lCellID).second) {
                                vCell_combined.push_back(lake_cell);
                            }
                        }
                    }
                    for (const auto& stream_cell : vCell_stream) {
                        if (seen_cell_ids.insert(stream_cell.lCellID).second) {
                            vCell_combined.push_back(stream_cell);
                        }
                    }
                    priority_flood_depression_filling_endorheic(vCell_combined);
                } else  // pure dem based endorheic
                {
                    for (iIterator = vCell_boundary.begin(); iIterator != vCell_boundary.end(); iIterator++) {
                        lCellIndex_active = (*iIterator).lCellIndex;
                        vCell_active[lCellIndex_active].iFlag_watershed_boundary_burned = 1;
                    }
                    if (iFlag_endorheic_lake == 1 && !vCell_lake_boundary.empty()) {
                        priority_flood_depression_filling_endorheic(vCell_lake_boundary);
                    }
                }
            }
        }
    } else {
        std::cout << "This is a global simulation" << std::endl;
        // global case
        if (iFlag_flowline == 1)  // with stream burning
        {
            if (iFlag_stream_burning_topology == 0) {
                for (int i = 0; i < nOutlet; i++) {
                    lCellID_outlet = aBasin[i].lCellID_outlet;
                    lCellIndex_outlet = mCellIdToIndex[lCellID_outlet];
                    dElevation_mean_center = vCell_active[lCellIndex_outlet].dElevation_mean;
                    // rasterization based stream burning
                    // this will make sure the outlet is the lowest point in the beginning
                    vCell_active[lCellIndex_outlet].dElevation_mean =
                        dElevation_mean_center - 20 * dBreach_threshold;  //    deep reduction
                    if (cParameter.iFlag_elevation_profile == 1) {
                        float new_p0 = vCell_active[lCellIndex_outlet].dElevation_profile0 - 20 * dBreach_threshold;
                        vCell_active[lCellIndex_outlet].update_elevation_profile(new_p0);
                    }
                    // set boundary as treated
                    vCell_active[lCellIndex_outlet].iFlag_depression_filling_treated = 1;
                    compset_stream_burning_without_topology(vCell_active[lCellIndex_outlet].lCellID);
                }
            } else  // topology is used
            {
                for (int i = 0; i < nOutlet; i++) {
                    // topology based stream burning
                    lCellID_outlet = aBasin[i].lCellID_outlet;
                    lCellIndex_outlet = mCellIdToIndex[lCellID_outlet];
                    dElevation_mean_center = vCell_active[lCellIndex_outlet].dElevation_mean;
                    vCell_active[lCellIndex_outlet].dElevation_mean = dElevation_mean_center - 10;
                    if (cParameter.iFlag_elevation_profile == 1) {
                        float new_p0 = vCell_active[lCellIndex_outlet].dElevation_profile0 - 10;
                        vCell_active[lCellIndex_outlet].update_elevation_profile(new_p0);
                    }
                    // burn stream first, set flag as well
                    vCell_active[lCellIndex_outlet].iFlag_depression_filling_treated = 1;
                    compset_stream_burning_with_topology(vCell_active[lCellIndex_outlet].lCellID);
                }
            }
            // depression filling a new method will be used instead
            // the new method starts from here
            for (iIterator = vCell_boundary.begin(); iIterator != vCell_boundary.end(); iIterator++) {
                lCellIndex_active = (*iIterator).lCellIndex;
                vCell_active[lCellIndex_active].iFlag_depression_filling_treated = 1;
            }
            if (iFlag_endorheic_lake == 1 && !vCell_lake_boundary.empty()) {
                seen_cell_ids.clear();
                vCell_combined.clear();
                for (const auto& cell_item : vCell_boundary) {
                    if (seen_cell_ids.insert(cell_item.lCellID).second) {
                        vCell_combined.push_back(cell_item);
                    }
                }
                for (const auto& lake_cell : vCell_lake_boundary) {
                    if (seen_cell_ids.insert(lake_cell.lCellID).second) {
                        vCell_combined.push_back(lake_cell);
                    }
                }
                priority_flood_depression_filling(vCell_combined);
            } else {
                priority_flood_depression_filling(vCell_boundary);
            }
        } else  // pure dem based
        {
            // the new method
            for (iIterator = vCell_boundary.begin(); iIterator != vCell_boundary.end(); iIterator++) {
                lCellIndex_active = (*iIterator).lCellIndex;
                vCell_active[lCellIndex_active].iFlag_depression_filling_treated = 1;
            }
            // vCell_boundary may be the actual watershed boundary because pyflowline uses the boundary to generate the
            // mesh
            priority_flood_depression_filling(vCell_boundary);
        }
    }

    return error_code;
}

/**
 * @brief
 *
 * @param lCellID_in
 * @return int
 */
int compset::compset_find_land_ocean_interface_neighbors(long lCellID_in) {
    int error_code = 1;
    int iNeighbor;
    int iVertex;
    int iFlag_depression_filling_treated;
    long lCellIndex = mCellIdToIndex[lCellID_in];
    long lCellIndex_neighbor;
    std::vector<long> aNeighbor;
    std::vector<long> vNeighbor_land;
    std::vector<long>::iterator iIterator_neighbor;
    vNeighbor_land = vCell_active[lCellIndex].vNeighbor_land;
    for (iIterator_neighbor = vNeighbor_land.begin(); iIterator_neighbor != vNeighbor_land.end();
         iIterator_neighbor++) {
        lCellIndex_neighbor = mCellIdToIndex[*iIterator_neighbor];
        iNeighbor = vCell_active[lCellIndex_neighbor].nNeighbor_land;
        iVertex = vCell_active[lCellIndex_neighbor].nVertex;  // be careful, this is not right for some meshes
        iFlag_depression_filling_treated = vCell_active[lCellIndex_neighbor].iFlag_depression_filling_treated;
        if (iNeighbor < iVertex) {
            if (iFlag_depression_filling_treated != 1) {
                vCell_active[lCellIndex_neighbor].iFlag_depression_filling_treated = 1;
                vContinent_boundary.push_back(vCell_active[lCellIndex_neighbor]);
                compset_find_land_ocean_interface_neighbors(*iIterator_neighbor);
            }
        }
    }

    return error_code;
}

/**
 * find the continent boundary, this method may NOT work with mesh with holes
 * @param lCellID_in
 * @return
 */
int compset::compset_find_continent_boundary(long lCellID_in) {
    int error_code = 1;
    long lCellIndex_neighbor;
    lCellIndex_neighbor = mCellIdToIndex[lCellID_in];
    vCell_active[lCellIndex_neighbor].iFlag_depression_filling_treated = 1;
    vContinent_boundary.push_back(vCell_active[lCellIndex_neighbor]);
    compset_find_land_ocean_interface_neighbors(lCellID_in);
    return error_code;
}

int compset::priority_flood_depression_filling(std::vector<hexagon>& vCell_boundary_in) {
    int error_code = 1;
    int iFlag_stream_burning_treated_neighbor;
    int iFlag_global = cParameter.iFlag_global;
    int iFlag_multiple_outlet = cParameter.iFlag_multiple_outlet;
    int iFlag_elevation_profile = cParameter.iFlag_elevation_profile;
    int iFlag_force_watershed_boundary = cParameter.iFlag_force_watershed_boundary;
    int iFlag_watershed_boundary_burned;
    int iFlag_watershed_boundary_burned_neighbor = 0;
    int iFlag_pit = 0;
    long lCellID_lowest;
    long lCellIndex_neighbor;
    long lCellID_neighbor;
    long lCellIndex_boundary;
    long lCellIndex_active;
    long lStep_count = 1;
    float dElevation_mean_center;
    float dElevation_mean_neighbor;
    float dElevation_profile0_center;
    float dElevation_profile0_neighbor;
    int iFlag_depression_filling_treated_neighbor;
    hexagon pCell_min;
    std::array<long, 3> aIndex_search;
    std::vector<long> vNeighbor_land;
    std::vector<long>::iterator iIterator_neighbor;
    std::vector<hexagon>::iterator iIterator;
    std::vector<hexagon> vCell_watershed_boundary;

    // push into the priority queue using std::priority_queue
    //  Creating the priority queue with the custom comparator
    std::priority_queue<hexagon, std::vector<hexagon>, std::greater<hexagon>> pq;  // priority queue
    std::queue<hexagon> pq_pit;                                                    // plain queue
    // Adding elements to the priority queue
    for (iIterator = vCell_boundary_in.begin(); iIterator != vCell_boundary_in.end(); iIterator++) {
        pq.push(*iIterator);
    }

    while (pq.size() > 0 || pq_pit.size() > 0) {
        if (pq_pit.size() > 0) {
            pCell_min = pq_pit.front();
            pq_pit.pop();
        } else {
            pCell_min = pq.top();
            pq.pop();
        }
        // get Cell id — re-read all mutable fields from vCell_active to avoid stale snapshot values
        lCellID_lowest = pCell_min.lCellID;
        lCellIndex_active = pCell_min.lCellIndex;
        iFlag_watershed_boundary_burned = vCell_active[lCellIndex_active].iFlag_watershed_boundary_burned;
        dElevation_mean_center = vCell_active[lCellIndex_active].dElevation_mean;
        dElevation_profile0_center = vCell_active[lCellIndex_active].dElevation_profile0;
        vNeighbor_land = vCell_active[lCellIndex_active].vNeighbor_land;
        // remove it from the queue
        // vCell_boundary_in.erase(vCell_boundary_in.begin() + lCellIndex_boundary);
        // pq.pop();
        // std::cout << "Depression filling removed: " << lCellID_lowest << std::endl;
        for (iIterator_neighbor = vNeighbor_land.begin(); iIterator_neighbor != vNeighbor_land.end();
             iIterator_neighbor++) {
            lCellIndex_neighbor = mCellIdToIndex[*iIterator_neighbor];
            lCellID_neighbor = vCell_active[lCellIndex_neighbor].lCellID;
            iFlag_depression_filling_treated_neighbor =
                vCell_active[lCellIndex_neighbor].iFlag_depression_filling_treated;
            iFlag_stream_burning_treated_neighbor = vCell_active[lCellIndex_neighbor].iFlag_stream_burning_treated;
            iFlag_watershed_boundary_burned_neighbor =
                vCell_active[lCellIndex_neighbor].iFlag_watershed_boundary_burned;
            dElevation_mean_neighbor = vCell_active[lCellIndex_neighbor].dElevation_mean;
            if (iFlag_depression_filling_treated_neighbor != 1)  // not depression filling treated yet
            {
                if (iFlag_watershed_boundary_burned == 1) {
                    if (iFlag_watershed_boundary_burned_neighbor == 1) {
                        // both are on the watershed boundary, then no need to change the elevation?
                        if (iFlag_stream_burning_treated_neighbor == 1)  // but was treated by stream burning already
                        {
                            vCell_active[lCellIndex_neighbor].iFlag_depression_filling_treated = 1;
                            pq.push(vCell_active[lCellIndex_neighbor]);
                            vCell_watershed_boundary.push_back(
                                vCell_active[lCellIndex_neighbor]);  // this is the watershed boundary cell
                        } else {
                            // careful, should be change elevation?
                            /*
                            vCell_priority_flood.push_back(vCell_active[lCellIndex_neighbor]); // animation
                            if (dElevation_mean_neighbor <= dElevation_mean_center)
                            {
                              iFlag_pit = 1;
                              vCell_active[lCellIndex_neighbor].dElevation_mean = dElevation_mean_center + 0.001 +
                            abs(dElevation_mean_neighbor) * 0.0001;
                            }
                            else
                            {
                              iFlag_pit = 0;
                            }
                            // elevation profile case
                            if (iFlag_elevation_profile == 1)
                            {
                              dElevation_profile0_neighbor = vCell_active[lCellIndex_neighbor].dElevation_profile0;
                              if (dElevation_profile0_neighbor <= dElevation_profile0_center)
                              {
                                vCell_active[lCellIndex_neighbor].dElevation_profile0 =
                                    dElevation_profile0_center + abs(dElevation_profile0_center) * 0.0001 + 0.0001;
                              }
                            }
                            vCell_active[lCellIndex_neighbor].iFlag_depression_filling_treated = 1;
                            */
                        }
                        // we should not push it in the initial queue if we don't change the elevation
                    } else {
                        // we dont want to let a non-watershed boudnary cell flows to the watershed boundary cell
                        if (iFlag_stream_burning_treated_neighbor ==
                            1)  // but was treated by stream burning already, may stil be outside the watershed
                        {
                            vCell_active[lCellIndex_neighbor].iFlag_depression_filling_treated = 1;
                            pq.push(vCell_active[lCellIndex_neighbor]);
                        } else {
                            // this cell might be outside the watershed, so we should not modify its elevation now, let
                            // the cell on the other side to consider it
                            continue;
                        }
                    }
                } else {
                    if (iFlag_watershed_boundary_burned_neighbor == 1) {
                        // reaching the edge
                        if (iFlag_stream_burning_treated_neighbor == 1)  // but was treated by stream burning already
                        {
                            vCell_active[lCellIndex_neighbor].iFlag_depression_filling_treated = 1;
                        } else {
                            vCell_priority_flood.push_back(vCell_active[lCellIndex_neighbor]);  // animation
                            float new_mean = dElevation_mean_neighbor;
                            if (dElevation_mean_neighbor <= dElevation_mean_center) {
                                iFlag_pit = 1;
                                new_mean = dElevation_mean_center + 0.001 + abs(dElevation_mean_neighbor) * 0.0001;
                            } else {
                                iFlag_pit = 0;
                            }
                            float new_p0 = -9999.0f;
                            // elevation profile case
                            if (iFlag_elevation_profile == 1) {
                                dElevation_profile0_neighbor = vCell_active[lCellIndex_neighbor].dElevation_profile0;
                                if (dElevation_profile0_neighbor <= dElevation_profile0_center) {
                                    new_p0 =
                                        dElevation_profile0_center + abs(dElevation_profile0_center) * 0.0001 + 0.0001;
                                }
                            }
                            vCell_active[lCellIndex_neighbor].update_elevation_profile(new_p0, new_mean);
                            vCell_active[lCellIndex_neighbor].iFlag_depression_filling_treated = 1;
                            // push into the queue
                            if (iFlag_pit == 1) {
                                pq_pit.push(vCell_active[lCellIndex_neighbor]);
                            } else {
                                pq.push(vCell_active[lCellIndex_neighbor]);  // be careful
                            }
                        }
                        vCell_watershed_boundary.push_back(
                            vCell_active[lCellIndex_neighbor]);  // this is the watershed boundary cell
                    } else {
                        // normal condition
                        if (iFlag_stream_burning_treated_neighbor == 1)  // but was treated by stream burning already
                        {
                            vCell_active[lCellIndex_neighbor].iFlag_depression_filling_treated = 1;
                            // replace with pq
                            // vCell_boundary_in.push_back(vCell_active[lCellIndex_neighbor]);
                            pq.push(vCell_active[lCellIndex_neighbor]);
                            // std::cout << "Depression filling pushed (type 1) : " << (*iIterator_neighbor) <<
                            // std::endl;
                        } else {
                            vCell_priority_flood.push_back(vCell_active[lCellIndex_neighbor]);  // animation
                            float new_mean = dElevation_mean_neighbor;
                            if (dElevation_mean_neighbor <= dElevation_mean_center) {
                                iFlag_pit = 1;
                                new_mean = dElevation_mean_center + 0.001 + abs(dElevation_mean_neighbor) * 0.0001;
                            } else {
                                iFlag_pit = 0;
                            }
                            float new_p0 = -9999.0f;
                            // elevation profile case
                            if (iFlag_elevation_profile == 1) {
                                dElevation_profile0_neighbor = vCell_active[lCellIndex_neighbor].dElevation_profile0;
                                if (dElevation_profile0_neighbor <= dElevation_profile0_center) {
                                    new_p0 =
                                        dElevation_profile0_center + abs(dElevation_profile0_center) * 0.0001 + 0.0001;
                                }
                            }
                            vCell_active[lCellIndex_neighbor].update_elevation_profile(new_p0, new_mean);
                            vCell_active[lCellIndex_neighbor].iFlag_depression_filling_treated = 1;
                            if (iFlag_pit == 1) {
                                pq_pit.push(vCell_active[lCellIndex_neighbor]);
                            } else {
                                pq.push(vCell_active[lCellIndex_neighbor]);  // be careful
                            }
                            // std::cout << "Depression filling pushed (type 2) : " << (*iIterator_neighbor) <<
                            // std::endl;
                        }
                    }
                }
            } else {
                // do nothing here
            }
        }
        lStep_count = lStep_count + 1;
        // std::flush(std::cout);
    }

    // should we re-check the missing cells?
    // there is a channce that some cells are never visited because they are surrounded by watershed boundary cells

    if (iFlag_force_watershed_boundary == 1) {
        // clear the queue first
        // Clear the queues properly
        while (!pq.empty()) {
            pq.pop();
        }
        while (!pq_pit.empty()) {
            pq_pit.pop();
        }
        for (iIterator = vCell_watershed_boundary.begin(); iIterator != vCell_watershed_boundary.end(); iIterator++) {
            pq.push(*iIterator);
        }

        while (pq.size() > 0 || pq_pit.size() > 0) {
            // in this loop, we do not need to check the watershed boundary flag anymore, only foucs on the depression
            // flag
            if (pq_pit.size() > 0) {
                pCell_min = pq_pit.front();
                pq_pit.pop();
            } else {
                pCell_min = pq.top();
                pq.pop();
            }
            lCellID_lowest = pCell_min.lCellID;
            lCellIndex_active = pCell_min.lCellIndex;
            dElevation_mean_center = (vCell_active[lCellIndex_active]).dElevation_mean;
            dElevation_profile0_center = (vCell_active[lCellIndex_active]).dElevation_profile0;
            vNeighbor_land = (vCell_active[lCellIndex_active]).vNeighbor_land;
            for (iIterator_neighbor = vNeighbor_land.begin(); iIterator_neighbor != vNeighbor_land.end();
                 iIterator_neighbor++) {
                lCellIndex_neighbor = mCellIdToIndex[*iIterator_neighbor];
                lCellID_neighbor = vCell_active[lCellIndex_neighbor].lCellID;
                iFlag_depression_filling_treated_neighbor =
                    vCell_active[lCellIndex_neighbor].iFlag_depression_filling_treated;
                iFlag_stream_burning_treated_neighbor = vCell_active[lCellIndex_neighbor].iFlag_stream_burning_treated;
                dElevation_mean_neighbor = vCell_active[lCellIndex_neighbor].dElevation_mean;
                if (iFlag_depression_filling_treated_neighbor != 1)  // not depression filling treated yet
                {
                    float new_mean = dElevation_mean_neighbor;
                    if (dElevation_mean_neighbor <= dElevation_mean_center) {
                        iFlag_pit = 1;
                        new_mean = dElevation_mean_center + 0.001 + abs(dElevation_mean_neighbor) * 0.0001;
                    } else {
                        iFlag_pit = 0;
                    }
                    float new_p0 = -9999.0f;
                    // elevation profile case
                    if (iFlag_elevation_profile == 1) {
                        dElevation_profile0_neighbor = vCell_active[lCellIndex_neighbor].dElevation_profile0;
                        if (dElevation_profile0_neighbor <= dElevation_profile0_center) {
                            new_p0 = dElevation_profile0_center + abs(dElevation_profile0_center) * 0.0001 + 0.0001;
                        }
                    }
                    vCell_active[lCellIndex_neighbor].update_elevation_profile(new_p0, new_mean);
                    vCell_active[lCellIndex_neighbor].iFlag_depression_filling_treated = 1;
                    if (iFlag_pit == 1) {
                        pq_pit.push(vCell_active[lCellIndex_neighbor]);
                    } else {
                        pq.push(vCell_active[lCellIndex_neighbor]);  // be careful
                    }
                } else {
                    // do nothing here
                }
            }
        }
    }
    return error_code;
}

int compset::priority_flood_depression_filling_endorheic(std::vector<hexagon>& vCell_boundary_in) {
    int error_code = 1;
    int iFlag_stream_burning_treated_neighbor;
    int iFlag_global = cParameter.iFlag_global;
    int iFlag_multiple_outlet = cParameter.iFlag_multiple_outlet;
    int iFlag_elevation_profile = cParameter.iFlag_elevation_profile;
    int iFlag_force_watershed_boundary = cParameter.iFlag_force_watershed_boundary;
    int iFlag_pit;
    long lCellID_lowest;
    long lCellIndex_neighbor;
    long lCellID_neighbor;
    long lCellIndex_boundary;
    long lCellIndex_active;
    long lStep_count = 1;
    float dElevation_mean_center;
    float dElevation_mean_neighbor;
    float dElevation_profile0_center;
    float dElevation_profile0_neighbor;
    int iFlag_depression_filling_treated_neighbor;
    int iFlag_watershed_boundary_burned;
    int iFlag_watershed_boundary_burned_neighbor;

    std::array<long, 3> aIndex_search;
    std::vector<long> vNeighbor_land;
    std::vector<long>::iterator iIterator_neighbor;
    std::vector<hexagon>::iterator iIterator;
    std::vector<hexagon> vCell_watershed_boundary;

    // push into the priority queue using std::priority_queue
    // Creating the priority queue with the custom comparator
    std::priority_queue<hexagon, std::vector<hexagon>, std::greater<hexagon>> pq;
    std::queue<hexagon> pq_pit;
    // Adding elements to the priority queue
    for (iIterator = vCell_boundary_in.begin(); iIterator != vCell_boundary_in.end(); iIterator++) {
        pq.push(*iIterator);
    }

    while (pq.size() > 0 || pq_pit.size() > 0) {
        hexagon pCell_min;
        if (pq_pit.size() > 0) {
            pCell_min = pq_pit.front();  // the first element
            pq_pit.pop();
        } else {
            pCell_min = pq.top();
            pq.pop();
        }
        // get Cell id
        lCellID_lowest = pCell_min.lCellID;
        lCellIndex_active = pCell_min.lCellIndex;
        iFlag_watershed_boundary_burned = (vCell_active[lCellIndex_active]).iFlag_watershed_boundary_burned;
        dElevation_mean_center = (vCell_active[lCellIndex_active]).dElevation_mean;
        dElevation_profile0_center = (vCell_active[lCellIndex_active]).dElevation_profile0;
        vNeighbor_land = (vCell_active[lCellIndex_active]).vNeighbor_land;
        // std::cout << "Depression filling removed: " << lCellID_lowest << std::endl;
        for (iIterator_neighbor = vNeighbor_land.begin(); iIterator_neighbor != vNeighbor_land.end();
             iIterator_neighbor++) {
            lCellIndex_neighbor = mCellIdToIndex[*iIterator_neighbor];
            iFlag_depression_filling_treated_neighbor =
                vCell_active[lCellIndex_neighbor].iFlag_depression_filling_treated;
            iFlag_stream_burning_treated_neighbor = vCell_active[lCellIndex_neighbor].iFlag_stream_burning_treated;
            iFlag_watershed_boundary_burned_neighbor =
                vCell_active[lCellIndex_neighbor].iFlag_watershed_boundary_burned;
            dElevation_mean_neighbor = vCell_active[lCellIndex_neighbor].dElevation_mean;
            if (iFlag_force_watershed_boundary == 1) {
                if (iFlag_watershed_boundary_burned == 1 && iFlag_watershed_boundary_burned_neighbor == 0) {
                    // A watershed boundary (ridge) cell must never expand into interior non-boundary cells!
                    continue;
                }
            }
            if (iFlag_depression_filling_treated_neighbor != 1)  // not depression filling treated yet
            {
                if (iFlag_stream_burning_treated_neighbor ==
                    1)  // but was treated by stream burning already, so it is the riparian zone land
                {
                    vCell_active[lCellIndex_neighbor].iFlag_depression_filling_treated = 1;
                    pq.push(vCell_active[lCellIndex_neighbor]);
                } else {
                    vCell_priority_flood.push_back(vCell_active[lCellIndex_neighbor]);  // animation
                    float new_mean = -9999.0f;
                    if (dElevation_mean_neighbor <= dElevation_mean_center) {
                        iFlag_pit = 1;
                        new_mean = dElevation_mean_center + 0.001 + abs(dElevation_mean_neighbor) * 0.0001;
                    } else {
                        iFlag_pit = 0;
                    }
                    float new_p0 = -9999.0f;
                    // elevation profile case, does this change the status if pit?
                    if (iFlag_elevation_profile == 1) {
                        dElevation_profile0_neighbor = vCell_active[lCellIndex_neighbor].dElevation_profile0;
                        if (dElevation_profile0_neighbor <= dElevation_profile0_center) {
                            new_p0 = dElevation_profile0_center + abs(dElevation_profile0_center) * 0.0001 + 0.0001;
                        }
                    }
                    if (new_mean != -9999.0f || new_p0 != -9999.0f) {
                        vCell_active[lCellIndex_neighbor].update_elevation_profile(new_p0, new_mean);
                    }
                    vCell_active[lCellIndex_neighbor].iFlag_depression_filling_treated = 1;
                    // stop here, we don't push boundary into the queue, why?
                    if (iFlag_watershed_boundary_burned_neighbor == 1) {
                        vCell_watershed_boundary.push_back(vCell_active[lCellIndex_neighbor]);
                    }
                    if (iFlag_pit == 1) {
                        pq_pit.push(vCell_active[lCellIndex_neighbor]);
                    } else {
                        pq.push(vCell_active[lCellIndex_neighbor]);  // be careful
                    }
                }
            } else {
                (vCell_active[lCellIndex_neighbor]).iFlag_depression_filling_treated = 1;
            }
        }
        lStep_count = lStep_count + 1;
        // std::flush(std::cout);
    }

    // should we re-check the missing cells?
    // there is a chance that some cells are never visited because they are surrounded by watershed boundary cells
    if (iFlag_force_watershed_boundary == 1) {
        while (!pq.empty()) {
            pq.pop();
        }
        while (!pq_pit.empty()) {
            pq_pit.pop();
        }
        for (iIterator = vCell_watershed_boundary.begin(); iIterator != vCell_watershed_boundary.end(); iIterator++) {
            pq.push(*iIterator);
        }

        while (pq.size() > 0 || pq_pit.size() > 0) {
            // in this second stage, we do not restrict boundary-to-interior flow anymore so that any
            // isolated interior pockets surrounded by ridges are guaranteed to be visited and filled
            hexagon pCell_min;
            if (pq_pit.size() > 0) {
                pCell_min = pq_pit.front();
                pq_pit.pop();
            } else {
                pCell_min = pq.top();
                pq.pop();
            }
            lCellID_lowest = pCell_min.lCellID;
            lCellIndex_active = pCell_min.lCellIndex;
            dElevation_mean_center = (vCell_active[lCellIndex_active]).dElevation_mean;
            dElevation_profile0_center = (vCell_active[lCellIndex_active]).dElevation_profile0;
            vNeighbor_land = (vCell_active[lCellIndex_active]).vNeighbor_land;
            for (iIterator_neighbor = vNeighbor_land.begin(); iIterator_neighbor != vNeighbor_land.end();
                 iIterator_neighbor++) {
                lCellIndex_neighbor = mCellIdToIndex[*iIterator_neighbor];
                lCellID_neighbor = vCell_active[lCellIndex_neighbor].lCellID;
                iFlag_depression_filling_treated_neighbor =
                    vCell_active[lCellIndex_neighbor].iFlag_depression_filling_treated;
                dElevation_mean_neighbor = vCell_active[lCellIndex_neighbor].dElevation_mean;
                if (iFlag_depression_filling_treated_neighbor != 1)  // not depression filling treated yet
                {
                    float new_mean = -9999.0f;
                    if (dElevation_mean_neighbor <= dElevation_mean_center) {
                        iFlag_pit = 1;
                        new_mean = dElevation_mean_center + 0.001 + abs(dElevation_mean_neighbor) * 0.0001;
                    } else {
                        iFlag_pit = 0;
                    }
                    float new_p0 = -9999.0f;
                    if (iFlag_elevation_profile == 1) {
                        dElevation_profile0_neighbor = vCell_active[lCellIndex_neighbor].dElevation_profile0;
                        if (dElevation_profile0_neighbor <= dElevation_profile0_center) {
                            new_p0 = dElevation_profile0_center + abs(dElevation_profile0_center) * 0.0001 + 0.0001;
                        }
                    }
                    if (new_mean != -9999.0f || new_p0 != -9999.0f) {
                        vCell_active[lCellIndex_neighbor].update_elevation_profile(new_p0, new_mean);
                    }
                    vCell_active[lCellIndex_neighbor].iFlag_depression_filling_treated = 1;
                    if (iFlag_pit == 1) {
                        pq_pit.push(vCell_active[lCellIndex_neighbor]);
                    } else {
                        pq.push(vCell_active[lCellIndex_neighbor]);
                    }
                }
            }
        }
    }
    return error_code;
}

std::vector<hexagon> compset::compset_obtain_lake_boundary(std::vector<hexagon>& vCell_in) {
    std::vector<hexagon> vCell_lake_boundary;
    for (const auto& cell_item : vCell_in) {
        if (cell_item.iFlag_lake_boundary == 1) {
            vCell_lake_boundary.push_back(cell_item);
        }
    }
    if (!vCell_lake_boundary.empty()) {
        return vCell_lake_boundary;
    }

    // Fallback: derive shoreline cells as lake cells with at least one non-lake land neighbor
    for (size_t idx = 0; idx < vCell_in.size(); ++idx) {
        if (vCell_in[idx].iFlag_lake != 1) {
            continue;
        }
        for (long lNeighborID : vCell_in[idx].vNeighbor_land) {
            auto it = mCellIdToIndex.find(lNeighborID);
            if (it != mCellIdToIndex.end() && vCell_in[it->second].iFlag_lake == 0) {
                vCell_in[idx].iFlag_lake_boundary = 1;
                vCell_lake_boundary.push_back(vCell_in[idx]);
                break;
            }
        }
    }
    return vCell_lake_boundary;
}
}  // namespace hexwatershed
