#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/type/Quat.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::utils {

class QuatFromEuler : public core::TaskNode {
public:

    core::DataLinkIn<Vec3d> d_euler;
    core::DataLinkOut<Quat> d_quat;

    // Internal task class
    class Task_QuatFromEuler : public core::LocalTask<QuatFromEuler>
                             , public core::TaskRequirement<core::TaskRequirement_Connected>
                             , public core::TaskInput<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation>
    {
    public:
        Task_QuatFromEuler(const core::BaseInitTask & init)
        : LocalTaskType(init)
        {}

        void on_modification(core::TaskEvent_Modification *) override {
            Quat & q = m_owner->d_quat.beginEdit();
            const Vec3d & e = m_owner->d_euler.getValue();

            q = Quat::fromEuler(
                e[0] * M_PI / 180.0,
                e[1] * M_PI / 180.0,
                e[2] * M_PI / 180.0
            );

            m_owner->d_quat.endEdit();
        }

        void on_validation(core::TaskEvent_TaskValidation * ) override {
            on_modification(nullptr);
        }
    };

    Task_QuatFromEuler m_task;

    QuatFromEuler()
    : d_euler(initLink(&d_euler, "euler", "Input Euler angles in degrees"))
    , d_quat(initLink(&d_quat, "quat", "Output quaternion converted from Euler angles"))
    , m_task(_init("Compute", "Compute quaternion from input Euler angles"))
    {
        // Task requirements
        m_task.addRequirementsConnected({&d_euler, &d_quat});

        // Inputs that trigger the task
        m_task.addInputModification({&d_euler});
    }

    const char * getHelp() const override {
        return "QuatFromEuler task node: converts a Vec3d of Euler angles (degrees) into a quaternion output.";
    }
};

}
