#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>
#include <Eigen/Dense>

namespace assist::utils {

class RigidTransformCalculate : public core::TaskNode {
public:

    core::DataLinkIn<Rigid3d>  d_rigid1;
    core::DataLinkIn<Rigid3d>  d_rigid2;
    core::DataLinkOut<Rigid3d> d_rigidOut;



    RigidTransformCalculate()
        : d_rigid1(initLink(&d_rigid1, "rigid1", "rigid1"))
        , d_rigid2(initLink(&d_rigid2, "rigid2", "rigid2"))
        , d_rigidOut(initLink(&d_rigidOut, "rigidOut", "Rigid Out"))

    {
        installTask("Compute", std::bind(&RigidTransformCalculate::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_rigid1,&d_rigid1,&d_rigidOut}))
                .addInputs(core::TaskInput_OnModification::create({&d_rigid1,&d_rigid2}))
                .addInputs(core::TaskInput_OnTaskValidation::create());
    }


    virtual void execute(core::TaskEvent* ) {
        Rigid3d & m_out = d_rigidOut.beginEdit();

        Vec3d outP = d_rigid2.getValue().getCenter() - d_rigid1.getValue().getCenter();
        Quat  outQ = d_rigid2.getValue().getOrientation().inverse() * d_rigid1.getValue().getOrientation();

        m_out.getCenter() = outP;
        m_out.getOrientation() = outQ;

        d_rigidOut.endEdit();
    }


};

}
