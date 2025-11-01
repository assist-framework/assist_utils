#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskPolicy.h>

namespace assist::utils {

class RigidFromPosQuat : public core::TaskNode {
public:

    core::DataLinkIn<Vector3> d_position;
    core::DataLinkIn<Quat> d_quat;
    core::DataLinkOut<Rigid3dTypes> d_rigid;

    // Internal task class
    class Task_RigidFromPosQuat
        : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation>
    {
    public:
        Task_RigidFromPosQuat(const core::BaseInitTask & init)
            : LocalTaskType(init)
        {
            m_owner = dynamic_cast<RigidFromPosQuat *>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification *) override {
            Rigid3dTypes & r = m_owner->d_rigid.beginEdit();
            r.getCenter() = m_owner->d_position.getValue();
            r.getOrientation() = m_owner->d_quat.getValue();
            m_owner->d_rigid.endEdit();
        }

        void on_validation(core::TaskEvent_TaskValidation * ev) override {
            on_modification(nullptr);
        }

    private:
        RigidFromPosQuat* m_owner;
    };

    Task_RigidFromPosQuat m_task;

    RigidFromPosQuat()
    : d_position(initLink(&d_position, "position", "Input position for rigid body"))
    , d_quat(initLink(&d_quat, "quat", "Input orientation as quaternion"))
    , d_rigid(initLink(&d_rigid, "rigid", "Output rigid body composed from position and quaternion"))
    , m_task(_init("Compute", "Create a Rigid3d from position and quaternion inputs"))
    {
        m_task.addRequirements(core::TaskRequirement_Connected::create({&d_position, &d_quat, &d_rigid}));
        m_task.addInputModification({&d_position, &d_quat});
    }

    static const char* description() {
        return "RigidFromPosQuat task node: constructs a Rigid3dTypes object from input position and quaternion.";
    }
};

}
