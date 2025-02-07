#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::utils {

class RigidDiff : public core::TaskNode {
public:

    core::DataLinkIn <Rigid3d> d_rigid_in_A;
	core::DataLinkIn <Rigid3d> d_rigid_in_B;
    core::DataLinkOut<double> d_pos_diff;
    core::DataLinkOut<double> d_angle_diff;

    RigidDiff()
    : d_rigid_in_A(initLink(&d_rigid_in_A, "in_A", "Input rigid A"))
    , d_rigid_in_B(initLink(&d_rigid_in_B, "in_B", "Input rigid B"))
    , d_pos_diff(initLink(&d_pos_diff, "pos_diff", "Position difference"))
    , d_angle_diff(initLink(&d_angle_diff, "angle_diff", "Angle difference in rad"))
	{
        installTask("Compute", std::bind(&RigidDiff::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_rigid_in_A,&d_rigid_in_B,&d_pos_diff,&d_angle_diff}))
        .addInputs(core::TaskInput_OnModification::create({&d_rigid_in_A,&d_rigid_in_B}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        ;
    }

    virtual void execute(core::TaskEvent* ) {
//        double pos_error = 0;
        double angle_error = 0;
        Vec3d error_pos;
        Vec3d axis;
        Quat error_ang;
        error_pos = d_rigid_in_A.getValue().getCenter()-d_rigid_in_B.getValue().getCenter();
        d_pos_diff.setValue(error_pos.norm());
        error_ang = d_rigid_in_A.getValue().getOrientation()*d_rigid_in_B.getValue().getOrientation().inverse();
        error_ang.quatToAxis(axis,angle_error);
        d_angle_diff.setValue(angle_error);


	}
};

}
