#include "cell.h"

#include <string>

namespace jsonmodel {
cell::cell() {
    lStream_segment_burned = -1;
    iStream_order_burned = -1;
    iFlag_watershed_boundary_burned = 0;
    iFlag_lake = 0;
    iFlag_lake_boundary = 0;
    iFlag_endorheic_sink = 0;
    lLakeID = -1;
    dAccumulation = 0.0;
    lCellID = -1;
    lCellID_downslope = -1;
    lCellID_downstream_burned = -1;
    lStream_segment = -1;
    lSubbasin = -1;
    lHillslope = -1;
    dElevation_mean = -9999.0;
    dElevation_profile0 = -9999.0;
    dElevation_raw = -9999.0;
    dLatitude_center_degree = -9999.0;
    dLongitude_center_degree = -9999.0;
    dArea = -9999.0;
    dLength = 0.0;
    dLength_flowline = 0.0;
    dDistance_to_downslope = -9999.0;
    dDistance_to_subbasin_outlet = -9999.0;
    dDistance_to_watershed_outlet = -9999.0;
    nEdge = 0;
    nVertex = 0;
    nNeighbor = 0;
    nNeighbor_land = 0;
    nNeighbor_ocean = 0;

    dSlope_between = -9999.0;
    dSlope_within = -9999.0;
    dSlope_profile = -9999.0;
}

cell::~cell() {}

bool cell::Deserialize(const rapidjson::Value& obj) {
    std::string sKey;
    sKey = "dElevation_mean";
    if (obj.HasMember(sKey.c_str())) {
        this->dElevation_mean = obj[sKey.c_str()].GetFloat();
        this->dElevation_raw = this->dElevation_mean;
    }
    sKey = "aElevation_profile";
    if (obj.HasMember(sKey.c_str()) && obj[sKey.c_str()].IsArray()) {
        const rapidjson::Value& arr = obj[sKey.c_str()];
        this->aElevation_profile.clear();
        for (rapidjson::SizeType i = 0; i < arr.Size(); ++i) {
            if (arr[i].IsNumber()) {
                this->aElevation_profile.push_back(arr[i].GetFloat());
            }
        }
        if (!this->aElevation_profile.empty()) {
            this->dElevation_profile0 = this->aElevation_profile[0];
        }
    }
    sKey = "dLatitude_center_degree";
    if (obj.HasMember(sKey.c_str())) {
        this->dLatitude_center_degree = obj[sKey.c_str()].GetFloat();
    }

    sKey = "dLongitude_center_degree";
    if (obj.HasMember(sKey.c_str())) {
        this->dLongitude_center_degree = obj[sKey.c_str()].GetFloat();
    }

    sKey = "dLength";
    if (obj.HasMember(sKey.c_str())) {
        this->dLength = obj[sKey.c_str()].GetFloat();
    }

    sKey = "dLength_flowline";
    if (obj.HasMember(sKey.c_str())) {
        this->dLength_flowline = obj[sKey.c_str()].GetFloat();
    }

    sKey = "dArea";
    if (obj.HasMember(sKey.c_str())) {
        this->dArea = obj[sKey.c_str()].GetDouble();
    }

    sKey = "lCellID";
    if (obj.HasMember(sKey.c_str())) {
        this->lCellID = obj[sKey.c_str()].GetInt64();
    }
    sKey = "lCellID_downstream_burned";
    if (obj.HasMember(sKey.c_str())) {
        this->lCellID_downstream_burned = obj[sKey.c_str()].GetInt64();
    }
    sKey = "iStream_segment_burned";  // temporary, will covnert to long if needed
    if (obj.HasMember(sKey.c_str())) {
        this->lStream_segment_burned = obj[sKey.c_str()].GetInt64();
    }
    sKey = "iStream_order_burned";
    if (obj.HasMember(sKey.c_str())) {
        this->iStream_order_burned = obj[sKey.c_str()].GetInt();
    }
    sKey = "iFlag_watershed_boundary_burned";
    if (obj.HasMember(sKey.c_str())) {
        this->iFlag_watershed_boundary_burned = obj[sKey.c_str()].GetInt();
    }
    sKey = "iFlag_lake";
    if (obj.HasMember(sKey.c_str())) {
        this->iFlag_lake = obj[sKey.c_str()].GetInt();
    }
    sKey = "iFlag_lake_boundary";
    if (obj.HasMember(sKey.c_str())) {
        this->iFlag_lake_boundary = obj[sKey.c_str()].GetInt();
    }
    sKey = "iFlag_endorheic_sink";
    if (obj.HasMember(sKey.c_str())) {
        this->iFlag_endorheic_sink = obj[sKey.c_str()].GetInt();
    }
    sKey = "lLakeID";
    if (obj.HasMember(sKey.c_str())) {
        this->lLakeID = obj[sKey.c_str()].GetInt64();
    }
    sKey = "nEdge";
    if (obj.HasMember(sKey.c_str())) {
        this->nEdge = obj[sKey.c_str()].GetInt();
    }
    sKey = "nNeighbor";
    if (obj.HasMember(sKey.c_str())) {
        this->nNeighbor = obj[sKey.c_str()].GetInt();
    }
    sKey = "nNeighbor_land";
    if (obj.HasMember(sKey.c_str())) {
        this->nNeighbor_land = obj[sKey.c_str()].GetInt();
    }
    sKey = "nNeighbor_ocean";
    if (obj.HasMember(sKey.c_str())) {
        this->nNeighbor_ocean = obj[sKey.c_str()].GetInt();
    }
    sKey = "nVertex";
    if (obj.HasMember(sKey.c_str())) {
        this->nVertex = obj[sKey.c_str()].GetInt();
    }
    // for (int i = 0; i < this->nEdge; i++)
    //{
    //	this->aEdge.push_back(obj["aEdge"][i].GetInt64());
    // }
    for (int i = 0; i < this->nNeighbor; i++) {
        this->aNeighbor.push_back(obj["aNeighbor"][i].GetInt64());
        this->aNeighbor_distance.push_back(obj["aNeighbor_distance"][i].GetFloat());
    }
    for (int i = 0; i < this->nNeighbor_land; i++) {
        this->aNeighbor_land.push_back(obj["aNeighbor_land"][i].GetInt64());
    }
    const rapidjson::Value& rVertex = obj["aVertex"];
    assert(rVertex.IsArray());

    for (int i = 0; i < this->nVertex; i++) {
        vertex pVertex;
        // pVertex.lVertexID = rVertex[i]["lVertexID"].GetInt64(); //how about ID?
        pVertex.dLongitude_degree = rVertex[i]["dLongitude_degree"].GetFloat();
        pVertex.dLatitude_degree = rVertex[i]["dLatitude_degree"].GetFloat();
        pVertex.dLongitude_radian = convert_degree_to_radian(pVertex.dLongitude_degree);
        pVertex.dLatitude_radian = convert_degree_to_radian(pVertex.dLatitude_degree);
        pVertex.dElevation = this->dElevation_raw;
        pVertex.update_location();
        this->vVertex.push_back(pVertex);
    }

    return true;
}

bool cell::Serialize(rapidjson::PrettyWriter<rapidjson::StringBuffer>* writer) const {
    std::vector<vertex>::const_iterator iIterator;
    // writer->SetIndent('\n',2);
    writer->StartObject();
    writer->String("lCellID");
    writer->Int64(lCellID);

    writer->String("lCellID_downstream_burned");
    writer->Int64(lCellID_downstream_burned);

    writer->String("lCellID_downslope");
    writer->Int64(lCellID_downslope);

    writer->String("lStream_segment");
    writer->Int64(lStream_segment);

    writer->String("lSubbasin");
    writer->Int64(lSubbasin);

    writer->String("lHillslope");
    writer->Int64(lHillslope);

    writer->String("dLongitude_center_degree");
    writer->Double(dLongitude_center_degree);
    writer->String("dLatitude_center_degree");
    writer->Double(dLatitude_center_degree);
    writer->String("dArea");
    writer->Double(dArea);
    writer->String("dElevation_raw");
    writer->Double(dElevation_raw);
    writer->String("dElevation");
    writer->Double(dElevation_mean);
    if (!aElevation_profile.empty()) {
        writer->String("aElevation_profile");
        writer->StartArray();
        for (float val : aElevation_profile) {
            writer->Double(val);
        }
        writer->EndArray();
    }
    writer->String("dSlope_between");
    writer->Double(dSlope_between);
    writer->String("dSlope_profile");
    writer->Double(dSlope_profile);
    // writer->String("dSlope_within");
    // writer->Double(dSlope_within);

    writer->String("dLength_conceptual");
    writer->Double(dLength);

    writer->String("dLength_flowline");
    writer->Double(dLength_flowline);

    writer->String("dDrainage_area");
    writer->Double(dAccumulation);
    writer->String("dDistance_to_downslope");
    writer->Double(dDistance_to_downslope);
    writer->String("dDistance_to_channel");
    writer->Double(dDistance_to_channel);
    writer->String("dDistance_to_subbasin_outlet");
    writer->Double(dDistance_to_subbasin_outlet);
    writer->String("dDistance_to_watershed_outlet");
    writer->Double(dDistance_to_watershed_outlet);
    // vertex information
    writer->Key("vVertex");
    writer->StartArray();
    for (iIterator = this->vVertex.begin(); iIterator != this->vVertex.end(); ++iIterator) {
        writer->StartObject();
        writer->Key("dLongitude_degree");
        writer->Double((*iIterator).dLongitude_degree);
        writer->Key("dLatitude_degree");
        writer->Double((*iIterator).dLatitude_degree);
        writer->EndObject();
    }

    writer->EndArray();

    writer->EndObject();

    return true;
}
}  // namespace jsonmodel
