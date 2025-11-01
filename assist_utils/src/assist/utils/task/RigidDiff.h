#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskPolicy.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/RigidTypes.h>

namespace assist::utils {

class RigidDiff : public core::TaskNode {
public:

    core::DataLinkIn<Rigid3d> d_rigid_in_A;
    core::DataLinkIn<Rigid3d> d_rigid_in_B;
    core::DataLinkOut<double> d_pos_diff;
    core::DataLinkOut<double> d_angle_diff;

    // -----------------------------------------------
    // Internal Task Definition
    // -----------------------------------------------
    class Task_RigidDiff
        : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_RigidDiff(const core::BaseInitTask & init)
        : LocalTaskType(init) {
            m_owner = dynamic_cast<RigidDiff *>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification *) override {
            double angle_error = 0.0;
            Vec3d error_pos;
            Vec3d axis;
            Quat error_ang;

            const Rigid3d & A = m_owner->d_rigid_in_A.getValue();
            const Rigid3d & B = m_owner->d_rigid_in_B.getValue();

            error_pos = A.getCenter() - B.getCenter();
            m_owner->d_pos_diff.setValue(error_pos.norm());

            error_ang = A.getOrientation() * B.getOrientation().inverse();
            error_ang.quatToAxis(axis, angle_error);
            m_owner->d_angle_diff.setValue(angle_error);
        }

        void on_validation(core::TaskEvent_TaskValidation *) override {
            on_modification(nullptr);
        }

    private:
        RigidDiff * m_owner = nullptr;
    };

    Task_RigidDiff m_task;

    // -----------------------------------------------
    // Constructor
    // -----------------------------------------------
    RigidDiff()
    : d_rigid_in_A(initLink(&d_rigid_in_A, "in_A", "Input rigid transform A"))
    , d_rigid_in_B(initLink(&d_rigid_in_B, "in_B", "Input rigid transform B"))
    , d_pos_diff(initLink(&d_pos_diff, "pos_diff", "Position difference magnitude"))
    , d_angle_diff(initLink(&d_angle_diff, "angle_diff", "Angular difference in radians"))
    , m_task(_init("Compute", "Compute rigid transformation difference")) {

        m_task.addRequirements(core::TaskRequirement_Connected::create({&d_rigid_in_A, &d_rigid_in_B, &d_pos_diff, &d_angle_diff}));

        m_task.addInputModification({&d_rigid_in_A, &d_rigid_in_B});
    }

    // -----------------------------------------------
    // Description
    // -----------------------------------------------
    static const char * description() {
        return R"md(
Computes the positional and angular difference between two rigid body transformations.

**Inputs**
- `in_A`, `in_B`: The two rigid transformations to compare.

**Outputs**
- `pos_diff`: Euclidean distance between the centers.
- `angle_diff`: Angular difference (in radians) between the orientations.
)md";
    }

};

}
