#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::utils {

class MarkerCompute : public core::TaskNode {


public:
    core::DataLinkIn<std::vector<Vec3d>> d_markerInhale;
    core::DataLinkIn<std::vector<Vec3d>> d_markerExhale;
    core::DataLinkIn<std::vector<double>> d_baryCoordIn;
    core::DataLinkOut<std::vector<Vec3d>>  d_markerDirect;


    MarkerCompute()
        : d_markerInhale(initLink(&d_markerInhale, "markerInhale", "d_markerInhale"))
        , d_markerExhale(initLink(&d_markerExhale, "markerExhale", "d_markerExhale"))       
        , d_baryCoordIn(initLink(&d_baryCoordIn, "baryCoordIn", "baryCoord"))
        , d_markerDirect(initLink(&d_markerDirect, "markerDirect", "markerDirect"))
    {

        installTask("calculatePoint", std::bind(&MarkerCompute::calculatePoint,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_markerDirect,&d_markerInhale,&d_markerExhale,&d_baryCoordIn}))
                .addInputs(core::TaskInput_OnModification::create({&d_baryCoordIn}))
                .addInputs(core::TaskInput_OnTaskValidation::create());
    }



    virtual void calculatePoint(core::TaskEvent* ) {

        int size = d_baryCoordIn.getValue().size();
        auto & markers = d_markerDirect.beginEdit();
        markers.clear();

        for(int i=0; i < size; i++){
            Vec3d a      = d_markerInhale.getValue()[i];
            Vec3d b      = d_markerExhale.getValue()[i];
            double alpha = d_baryCoordIn.getValue()[i];

            Vec3d p = a * alpha + (1-alpha) * b;

            markers.push_back(p);
        }
        d_markerDirect.endEdit();

    }

};
}

