#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/type/Vec.h>

namespace assist::utils {

class RigidDiff : public core::SimpleTaskNode
                , public core::TaskPolicy<core::TaskRequirement_Connected,core::TaskInput_OnModification,core::TaskInput_OnTaskValidation> {
public:

    core::DataLinkIn<Rigid3d> d_rigid_in_A;
    core::DataLinkIn<Rigid3d> d_rigid_in_B;
    core::DataLinkOut<double> d_pos_diff;
    core::DataLinkOut<double> d_angle_diff;

    RigidDiff()
        : d_rigid_in_A(_init("in_A", "Input rigid transform A"))
        , d_rigid_in_B(_init("in_B", "Input rigid transform B"))
        , d_pos_diff(_init("pos_diff", "Position difference magnitude"))
        , d_angle_diff(_init("angle_diff", "Angular difference in radians"))
    {
        addRequirementsConnected({&d_rigid_in_A, &d_rigid_in_B, &d_pos_diff, &d_angle_diff});
        addInputModification({&d_rigid_in_A, &d_rigid_in_B});
    }

    void on_modification(core::TaskEvent_Modification*) override {
        double angle_error = 0.0;
        Vec3d error_pos;
        Vec3d axis;
        Quat error_ang;

        const Rigid3d & A = d_rigid_in_A.getValue();
        const Rigid3d & B = d_rigid_in_B.getValue();

        error_pos = A.getCenter() - B.getCenter();
        d_pos_diff.setValue(error_pos.norm());

        error_ang = A.getOrientation() * B.getOrientation().inverse();
        error_ang.quatToAxis(axis, angle_error);
        d_angle_diff.setValue(angle_error);
    }

    void on_validation(core::TaskEvent_TaskValidation*) override {
        on_modification(nullptr);
    }
};

} // namespace assist::utils
