#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <Eigen/Dense>

namespace assist::utils {

class RigidTransformCalculate : public core::TaskNode {
public:

    core::DataLinkIn<Rigid3d> d_rigid1;
    core::DataLinkIn<Rigid3d> d_rigid2;
    core::DataLinkOut<Rigid3d> d_rigidOut;

    // Internal task class
    class Task_RigidTransformCalculate
        : public core::LocalTask<RigidTransformCalculate>
        , public core::TaskRequirement<core::TaskRequirement_Connected>
        , public core::TaskInput<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation>
    {
    public:
        Task_RigidTransformCalculate(const core::BaseInitTask & init)
        : LocalTaskType(init)
        {}

        void on_modification(core::TaskEvent_Modification *) override {
            Rigid3d & m_out = m_owner->d_rigidOut.beginEdit();

            Vec3d outP = m_owner->d_rigid2.getValue().getCenter() - m_owner->d_rigid1.getValue().getCenter();
            Quat  outQ = m_owner->d_rigid2.getValue().getOrientation().inverse() * m_owner->d_rigid1.getValue().getOrientation();

            m_out.getCenter() = outP;
            m_out.getOrientation() = outQ;

            m_owner->d_rigidOut.endEdit();
        }

        void on_validation(core::TaskEvent_TaskValidation * ev) override {
            on_modification(nullptr);
        }
    };

    Task_RigidTransformCalculate m_task;

    RigidTransformCalculate()
    : d_rigid1(initLink(&d_rigid1, "rigid1", "First input rigid body"))
    , d_rigid2(initLink(&d_rigid2, "rigid2", "Second input rigid body"))
    , d_rigidOut(initLink(&d_rigidOut, "rigidOut", "Output rigid body representing the transform from rigid1 to rigid2"))
    , m_task(_init("Compute", "Compute the relative transform between two rigid bodies"))
    {
        m_task.addRequirementsConnected({&d_rigid1, &d_rigid2, &d_rigidOut});
        m_task.addInputModification({&d_rigid1, &d_rigid2});
    }

    const char * getHelp() const override {
        return "RigidTransformCalculate task node: calculates the relative position and orientation between two Rigid3d inputs.";
    }
};

}
