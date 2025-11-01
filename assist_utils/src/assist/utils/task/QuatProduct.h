#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/model/tasks/TaskPolicy.h>

namespace assist::utils {

class QuatProduct : public core::TaskNode {
public:

    core::DataLinkIn<Quat> d_quat_in_A;
    core::DataLinkIn<Quat> d_quat_in_B;
    core::DataLinkOut<Quat> d_quat_out;

    // Internal task class
    class Task_QuatProduct
        : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation>
    {
    public:
        Task_QuatProduct(const core::BaseInitTask & init)
            : LocalTaskType(init)
        {
            m_owner = dynamic_cast<QuatProduct *>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification *) override {
            Quat & q = m_owner->d_quat_out.beginEdit();
            q = m_owner->d_quat_in_A.getValue() * m_owner->d_quat_in_B.getValue();
            m_owner->d_quat_out.endEdit();
        }

        void on_validation(core::TaskEvent_TaskValidation * ev) override {
            on_modification(nullptr);
        }

    private:
        QuatProduct* m_owner;
    };

    Task_QuatProduct m_task;

    QuatProduct()
    : d_quat_in_A(initLink(&d_quat_in_A, "in_A", "First input quaternion"))
    , d_quat_in_B(initLink(&d_quat_in_B, "in_B", "Second input quaternion"))
    , d_quat_out(initLink(&d_quat_out, "quat_out", "Output quaternion product"))
    , m_task(_init("Compute", "Compute the quaternion product of two input quaternions"))
    {
        m_task.addRequirements(core::TaskRequirement_Connected::create({&d_quat_in_A, &d_quat_in_B, &d_quat_out}));
        m_task.addInputModification({&d_quat_in_A, &d_quat_in_B});
    }

    static const char* description() {
        return "QuatProduct task node: multiplies two quaternions to produce an output quaternion.";
    }
};

}
