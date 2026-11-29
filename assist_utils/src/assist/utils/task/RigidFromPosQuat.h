#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/type/RigidTypes.h>

namespace assist::utils {

// Inverse of PosQuatFromRigid, retained for migrated robot-control graphs.
class RigidFromPosQuat : public core::SimpleTaskNode,
                         public core::TaskRequirement_Connected,
                         public core::TaskInput_OnModification,
                         public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkIn<Vec3d> d_position;
    core::DataLinkIn<Quat> d_quat;
    core::DataLinkOut<Rigid3dTypes> d_rigid;

    RigidFromPosQuat()
        : d_position(_init("position", "Input rigid-body position"))
        , d_quat(_init("quat", "Input rigid-body orientation"))
        , d_rigid(_init("rigid", "Composed rigid body")) {
        addRequirementsConnected({&d_position, &d_quat, &d_rigid});
        addInputModification({&d_position, &d_quat});
    }

    void on_modification(core::TaskEvent_Modification*) override {
        d_rigid.setValue(Rigid3dTypes(d_position.getValue(), d_quat.getValue()));
    }

    void on_validation(core::TaskEvent_TaskValidation*) override {
        on_modification(nullptr);
    }
};

} // namespace assist::utils
