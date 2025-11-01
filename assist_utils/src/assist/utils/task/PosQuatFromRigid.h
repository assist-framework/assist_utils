#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskPolicy.h>

namespace assist::utils {

class PosQuatFromRigid : public core::TaskNode {
public:

    core::DataLinkOut<Vector3> d_position;
    core::DataLinkOut<Quat> d_quat;
    core::DataLinkIn<Rigid3dTypes> d_rigid;

    // Internal task class
    class Task_PosQuatFromRigid
        : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation>
    {
    public:
        Task_PosQuatFromRigid(const core::BaseInitTask & init)
            : LocalTaskType(init)
        {
            m_owner = dynamic_cast<PosQuatFromRigid *>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification *) override {
            m_owner->d_position.setValue(m_owner->d_rigid.getValue().getCenter());
            m_owner->d_quat.setValue(m_owner->d_rigid.getValue().getOrientation());
        }

        void on_validation(core::TaskEvent_TaskValidation * ev) override {
            on_modification(nullptr);
        }

    private:
        PosQuatFromRigid* m_owner;
    };

    Task_PosQuatFromRigid m_task;

    PosQuatFromRigid()
    : d_position(initLink(&d_position, "position", "Output position extracted from rigid"))
    , d_quat(initLink(&d_quat, "quat", "Output orientation as quaternion from rigid"))
    , d_rigid(initLink(&d_rigid, "rigid", "Input rigid body to extract position and orientation"))
    , m_task(_init("Compute", "Compute position and quaternion from rigid input"))
    {
        // Task requirements
        m_task.addRequirements(core::TaskRequirement_Connected::create({&d_rigid, &d_position, &d_quat}));

        // Inputs for triggering the task
        m_task.addInputModification({&d_rigid});
    }

    static const char* description() {
        return "PosQuatFromRigid task node: extracts the position and quaternion from a Rigid3d input.";
    }
};

}
