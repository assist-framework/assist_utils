#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskPolicy.h>

namespace assist::utils {

class RigidProduct : public core::TaskNode {
public:

    core::DataLinkIn<Rigid3d> d_rigid_in_A;
    core::DataLinkIn<Rigid3d> d_rigid_in_B;
    core::Params<bool> p_inverse_A;
    core::Params<bool> p_inverse_B;
    core::DataLinkOut<Rigid3d> d_rigid_out;

    // Internal task class
    class Task_RigidProduct
        : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation>
    {
    public:
        Task_RigidProduct(const core::BaseInitTask & init)
            : LocalTaskType(init)
        {
            m_owner = dynamic_cast<RigidProduct *>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification *) override {
            Rigid3d & q = m_owner->d_rigid_out.beginEdit();

            Mat4x4 matQ = ((m_owner->p_inverse_A.getValue() ? m_owner->d_rigid_in_A.getValue().transform().inverted() : m_owner->d_rigid_in_A.getValue().transform())
                         * (m_owner->p_inverse_B.getValue() ? m_owner->d_rigid_in_B.getValue().transform().inverted() : m_owner->d_rigid_in_B.getValue().transform()));

            Mat3x3d M;
            Vector3 p;
            for (unsigned j = 0; j < 3; j++) {
                p[j] = matQ[j][3];
                for (unsigned i = 0; i < 3; i++)
                    M[j][i] = matQ[j][i];
            }

            Quat tempq;
            tempq.fromMatrix(M);
            tempq.normalize();

            q = Rigid3d(p, tempq);
            m_owner->d_rigid_out.endEdit();
        }

        void on_validation(core::TaskEvent_TaskValidation * ev) override {
            on_modification(nullptr);
        }

    private:
        RigidProduct* m_owner;
    };

    Task_RigidProduct m_task;

    RigidProduct()
    : d_rigid_in_A(initLink(&d_rigid_in_A, "in_A", "First input rigid body"))
    , d_rigid_in_B(initLink(&d_rigid_in_B, "in_B", "Second input rigid body"))
    , p_inverse_A(initParams(&p_inverse_A, false, "inverseA", "Invert the first rigid body before multiplication"))
    , p_inverse_B(initParams(&p_inverse_B, false, "inverseB", "Invert the second rigid body before multiplication"))
    , d_rigid_out(initLink(&d_rigid_out, "rigid_out", "Output rigid body after multiplication"))
    , m_task(_init("Compute", "Compute the product of two rigid bodies, optionally inverting inputs"))
    {
        m_task.addRequirements(core::TaskRequirement_Connected::create({&d_rigid_in_A, &d_rigid_in_B, &d_rigid_out}));
        m_task.addInputModification({&d_rigid_in_A, &d_rigid_in_B});
    }

    static const char* description() {
        return "RigidProduct task node: multiplies two Rigid3d inputs to produce an output, with optional inversion of each input.";
    }
};

}
