#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::utils {

class TrajectoryGeneration : public core::TaskNode {


public:
    core::DataLinkIn<Vec3d> d_SkinStart;
    core::DataLinkIn<Vec3d> d_LiverStart;
    core::DataLinkIn<double> d_Distance;
    core::DataLinkOut<Vec3d> d_LiverEnd;
;

    TrajectoryGeneration()
        : d_SkinStart(initLink(&d_SkinStart, "skinStart", "Start Point of Skin"))
        , d_LiverStart(initLink(&d_LiverStart, "LiverStart", "Start Point of Liver"))
        , d_LiverEnd(initLink(&d_LiverEnd, "LiverEnd", "Liver Tumor"))
        , d_Distance(initLink(&d_Distance, "d_Distance", "d_Distance"))

    {
        installTask("Compute", std::bind(&TrajectoryGeneration::calculate,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_SkinStart,&d_LiverStart,&d_LiverEnd,
                                                                          &d_Distance}))
                .addInputs(core::TaskInput_OnModification::create({&d_SkinStart,&d_LiverStart,&d_Distance}))
                .addInputs(core::TaskInput_OnTaskValidation::create());
    }


    virtual void calculate(core::TaskEvent* ) {

        Vec3d norm = (d_LiverStart.getValue() - d_SkinStart.getValue()).normalized();
        d_LiverEnd.setValue(d_LiverStart.getValue() + norm * d_Distance.getValue());
    }

};
}

