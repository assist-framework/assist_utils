#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <Eigen/Dense>

namespace assist::utils {

class RigidTransformCalculate : public core::SimpleTaskNode
                              , public core::TaskPolicy<core::TaskRequirement_Connected,
                                                        core::TaskInput_OnModification,
                                                        core::TaskInput_OnTaskValidation> {
public:

    core::DataLinkIn<Rigid3d> d_rigid1;
    core::DataLinkIn<Rigid3d> d_rigid2;
    core::DataLinkOut<Rigid3d> d_rigidOut;

    RigidTransformCalculate()
        : d_rigid1(initLink(&d_rigid1, "rigid1", "First input rigid body"))
        , d_rigid2(initLink(&d_rigid2, "rigid2", "Second input rigid body"))
        , d_rigidOut(initLink(&d_rigidOut, "rigidOut", "Output rigid body representing the transform from rigid1 to rigid2"))
    {
        addRequirementsConnected({&d_rigid1, &d_rigid2, &d_rigidOut});
        addInputModification({&d_rigid1, &d_rigid2});
    }

    void on_modification(core::TaskEvent_Modification*) override {
        Rigid3d & m_out = d_rigidOut.beginEdit();

        Vec3d outP = d_rigid2.getValue().getCenter() - d_rigid1.getValue().getCenter();
        Quat  outQ = d_rigid2.getValue().getOrientation().inverse() * d_rigid1.getValue().getOrientation();

        m_out.getCenter() = outP;
        m_out.getOrientation() = outQ;

        d_rigidOut.endEdit();
    }

    void on_validation(core::TaskEvent_TaskValidation*) override {
        on_modification(nullptr);
    }
};

} // namespace assist::utils
