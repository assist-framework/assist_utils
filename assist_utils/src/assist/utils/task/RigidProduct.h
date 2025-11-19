#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::utils {

class RigidProduct : public core::SimpleTaskNode
                   , public core::TaskPolicy<core::TaskRequirement_Connected,core::TaskInput_OnModification,core::TaskInput_OnTaskValidation> {
public:

    core::DataLinkIn<Rigid3d> d_rigid_in_A;
    core::DataLinkIn<Rigid3d> d_rigid_in_B;
    core::Params<bool>        p_inverse_A;
    core::Params<bool>        p_inverse_B;
    core::DataLinkOut<Rigid3d> d_rigid_out;

    RigidProduct()
    : d_rigid_in_A(initLink(&d_rigid_in_A, "in_A", "First input rigid body"))
    , d_rigid_in_B(initLink(&d_rigid_in_B, "in_B", "Second input rigid body"))
    , p_inverse_A(initParams(&p_inverse_A, false, "inverseA", "Invert the first rigid body before multiplication"))
    , p_inverse_B(initParams(&p_inverse_B, false, "inverseB", "Invert the second rigid body before multiplication"))
    , d_rigid_out(initLink(&d_rigid_out, "rigid_out", "Output rigid body after multiplication"))
    {
        addRequirementsConnected({&d_rigid_in_A, &d_rigid_in_B, &d_rigid_out});
        addInputModification({&d_rigid_in_A, &d_rigid_in_B});
    }

    void on_modification(core::TaskEvent_Modification*) override {
        Rigid3d & q = d_rigid_out.beginEdit();

        Mat4x4 matQ =
            ((p_inverse_A.getValue() ? d_rigid_in_A.getValue().transform().inverted()
                                     : d_rigid_in_A.getValue().transform())
           * (p_inverse_B.getValue() ? d_rigid_in_B.getValue().transform().inverted()
                                     : d_rigid_in_B.getValue().transform()));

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
        d_rigid_out.endEdit();
    }

    void on_validation(core::TaskEvent_TaskValidation*) override {
        on_modification(nullptr);
    }
};

} // namespace assist::utils
