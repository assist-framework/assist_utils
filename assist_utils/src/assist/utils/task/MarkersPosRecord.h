#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::utils {

class MarkersPosRecord : public core::TaskNode {
public:
    core::DataLinkIn<bool> d_confirmMarkerPos;
    core::DataLinkIn<std::vector<Vec3d>> d_currentMarkersPos;
    core::DataLinkOut<std::vector<Vec3d>> d_markersPosToTrack;



    MarkersPosRecord()
        : d_confirmMarkerPos(initLink(&d_confirmMarkerPos, "confirmMarkerPos", "confirm Marker Pos"))
        , d_currentMarkersPos(initLink(&d_currentMarkersPos, "currentMarkerPos", "current Markers Pos"))
        , d_markersPosToTrack(initLink(&d_markersPosToTrack, "markersPosToTrack", "To Follow"))

    {
        installTask("getMarkerPosToTrack", std::bind(&MarkersPosRecord::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_confirmMarkerPos,&d_currentMarkersPos,&d_markersPosToTrack}))
                .addInputs(core::TaskInput_OnModification::create({&d_confirmMarkerPos}))
                .addInputs(core::TaskInput_OnTaskValidation::create());
    }

    virtual void init() override{

    }

    virtual void execute(core::TaskEvent* ) {
        m_markerSize = d_currentMarkersPos.getValue().size();
        if (d_confirmMarkerPos.getValue() && m_markerSize > 0){
            auto & markerPostoTrack = d_markersPosToTrack.beginEdit();

            for(size_t i = 0; i < m_markerSize; i++)
                markerPostoTrack.push_back(d_currentMarkersPos.getValue()[i]);
            d_markersPosToTrack.endEdit();

        }
    }

private:    
    size_t m_markerSize;
};

}
