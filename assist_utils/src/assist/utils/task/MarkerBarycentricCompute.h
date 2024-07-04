#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::utils {

class MarkerBarycentricCompute : public core::TaskNode {


public:
    core::DataLinkIn<std::vector<Vec3d>> d_marker;
    core::DataLinkIn<std::vector<Vec3d>> d_markerInhale;
    core::DataLinkIn<std::vector<Vec3d>> d_markerExhale;
    core::DataLinkOut<std::vector<double>> d_baryCoord;

    core::DataLinkIn<std::vector<double>> d_baryCoordIn;
    core::DataLinkOut<std::vector<Vec3d>>  d_markerDirect;


    MarkerBarycentricCompute()
        : d_marker(initLink(&d_marker, "markers", "Markers"))
        , d_markerInhale(initLink(&d_markerInhale, "markerInhale", "d_markerInhale"))
        , d_markerExhale(initLink(&d_markerExhale, "markerExhale", "d_markerExhale"))
        , d_baryCoord(initLink(&d_baryCoord, "baryCoord", "baryCoord"))
        , d_baryCoordIn(initLink(&d_baryCoordIn, "baryCoordIn", "baryCoord"))
        , d_markerDirect(initLink(&d_markerDirect, "markerDirect", "markerDirect"))
    {
        installTask("Compute", std::bind(&MarkerBarycentricCompute::calculate,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_marker,&d_markerInhale,&d_markerExhale,&d_baryCoord}))
                .addInputs(core::TaskInput_OnModification::create({&d_marker}))
                .addInputs(core::TaskInput_OnTaskValidation::create());

        installTask("calculatePoint", std::bind(&MarkerBarycentricCompute::calculatePoint,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_markerDirect,&d_markerInhale,&d_markerExhale,&d_baryCoordIn}))
                .addInputs(core::TaskInput_OnModification::create({&d_baryCoordIn}))
                .addInputs(core::TaskInput_OnTaskValidation::create());
    }


    virtual void calculate(core::TaskEvent* ) {

        int size = d_marker.getValue().size();
        auto & bary = d_baryCoord.beginEdit();
        bary.clear();

        for(int i=0; i < size; i++){
            Vec3d a   = d_markerInhale.getValue()[i];
            Vec3d b   = d_markerExhale.getValue()[i];
            Vec3d c   = d_marker.getValue()[i];
            double alpha = (c-a).norm()/(b-a).norm();
            bary.push_back(alpha);
        }
        d_baryCoord.endEdit();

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

