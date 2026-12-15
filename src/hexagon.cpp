
/**
 * @file hexagon.cpp
 * @author Chang Liao (chang.liao@pnnl.gov)
 * @brief
 * @version 0.1
 * @date 2019-06-11Created by Chang Liao on 4/26/18.
 *
 * @copyright Copyright (c) 2019
 *
 */

#include "hexagon.h"

namespace hexwatershed {

hexagon::hexagon() {
    iFlag_confluence = 0;
    iFlag_active = 0;
    iFlag_watershed = 0;  // in any pre-defined watershed
    iFlag_first_reach = 0;
    iFlag_last_reach = 0;
    iFlag_headwater = 0;
    iFlag_stream = -1;
    iFlag_stream_burned = 0;
    iFlag_watershed_boundary_burned = 0;
    iFlag_lake = 0;
    iFlag_lake_boundary = 0;
    iFlag_endorheic_sink = 0;
    lLakeID = -1;

    iFlag_stream_burning_treated = 0;
    iFlag_depression_filling_treated = 0;

    iFlag_headwater_hillslope = 0;
    iFlag_left_hillslope = 0;
    iFlag_right_hillslope = 0;
    lHillslope = 0;

    iFlag_confluence_burned = 0;
    iFlag_headwater_burned = 0;
    lStream_segment_burned = -1;
    lCellID_downstream_burned = -1;  // only assign it if we found on
    iStream_order_burned = -1;
    iFlag_outlet = -1;
    lCellID_downslope_dominant = -1;

    lCellIndex = -1;
    lCellIndex_watershed = -1;
    lCellIndex_subbasin = -1;

    dAccumulation = 0.0;

    lSubbasin = -1;
    lSegment = -1;
    lWatershed = -1;  // the watershed it belongs to

    iSegment_order = -1;

    lSegment_downstream = -1;

    nUpslope = 0;
    nUpstream = 0;

    nVertex = -1;
    dArea = -9999.0;
    dElevation_mean = 0.0;
    dElevation_downstream = -9999.0;

    dSlope = 0.0;
    dSlope_within = 0.0;
    dSlope_max_downslope = 0.0;
    dSlope_min_downslope = 0.0;
    dSlope_mean_downslope = 0.0;
    dSlope_max_upslope = 0.0;
    dSlope_min_upslope = 0.0;
    dSlope_mean_upslope = 0.0;
    dSlope_elevation_profile0 = 0.0;
    // dSlope_mean_between= 0.0;

    dz = -9999.0;

    dTwi = 0.0;
    dLength_stream_conceptual = 0.0;
    dLength_stream_burned = 0.0;

    dDistance_to_downslope = 0.0;
    dDistance_to_subbasin_outlet = 0.0;
    dDistance_to_watershed_outlet = 0.0;
    dLength_edge_mean = 0.0;
}

hexagon::~hexagon() {}

/**
 * @brief calculate the mean edge length
 *
 * @return int
 */
int hexagon::calculate_average_edge_length() {
    int error_code = 1;
    float dLength = 0.0;
    std::vector<edge>::iterator iIterator;
    for (iIterator = vEdge.begin(); iIterator != vEdge.end(); iIterator++) {
        dLength = dLength + (*iIterator).dLength;
    }
    dLength_edge_mean = dLength / (nEdge);
    return error_code;
}

/**
 * @brief calculate the effective resolution using area
 *
 * @return int
 */
int hexagon::calculate_effective_resolution() {
    int error_code = 1;
    float dLength = 0.0;
    dLength = sqrt(dArea);
    dResolution_effective = dLength;
    dLength_stream_conceptual = dResolution_effective;
    dLength_edge_mean = dResolution_effective;
    return error_code;
}

/**
 * @brief update the x y z location
 *
 * @return int
 */
int hexagon::update_location() {
    int error_code = 1;

    std::array<float, 3> aLocation =
        calculate_location_based_on_lon_lat_radian(dLongitude_center_radian, dLatitude_center_radian, dElevation_mean);
    dx = aLocation[0];
    dy = aLocation[1];
    dz = aLocation[2];

    return error_code;
}

bool hexagon::operator>(const hexagon& other) const { return dElevation_mean > other.dElevation_mean; }

void hexagon::update_elevation_profile(float new_profile0, float new_mean) {
    // 1. Mean is the master governing variable
    if (new_mean != -9999.0f) {
        this->dElevation_mean = new_mean;
    }

    // 2. Profile0 is updated, but strictly guided and capped by mean
    if (new_profile0 != -9999.0f) {
        this->dElevation_profile0 = new_profile0;
    }

    // Channel bed can never exceed the mean elevation
    if (this->dElevation_profile0 > this->dElevation_mean) {
        this->dElevation_profile0 = this->dElevation_mean;
    }

    // 3. Harmonize the full profile percentiles
    if (!this->aElevation_profile.empty()) {
        this->aElevation_profile[0] = this->dElevation_profile0;
        // Monotonic non-decreasing pass: p[i] >= p[i-1]
        for (size_t i = 1; i < this->aElevation_profile.size(); ++i) {
            if (this->aElevation_profile[i] < this->aElevation_profile[i - 1]) {
                this->aElevation_profile[i] = this->aElevation_profile[i - 1] + 0.0001f;
            }
        }
        // Upper bound check: highest peak (p100) must be >= mean
        size_t nLast = this->aElevation_profile.size() - 1;
        if (this->aElevation_profile[nLast] < this->dElevation_mean) {
            this->aElevation_profile[nLast] = this->dElevation_mean + 0.0001f;
        }
    }
}

}  // namespace hexwatershed
