#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::utils {

class PosQuatFromRigid : public core::SimpleTaskNode
                       , public core::TaskPolicy<core::TaskRequirement_Connected,core::TaskInput_OnModification,core::TaskInput_OnTaskValidation> {
public:

    core::DataLinkOut<Vector3> d_position;
    core::DataLinkOut<Quat>    d_quat;
    core::DataLinkIn<Rigid3dTypes> d_rigid;

    PosQuatFromRigid()
        : d_position(_init("position", "Output position extracted from rigid body"))
        , d_quat(_init("quat", "Output orientation as quaternion from rigid body"))
        , d_rigid(_init("rigid", "Input rigid body to extract position and orientation"))
    {
        addRequirementsConnected({&d_rigid, &d_position, &d_quat});
        addInputModification({&d_rigid});
    }

    void on_modification(core::TaskEvent_Modification*) override {
        d_position.setValue(d_rigid.getValue().getCenter());
        d_quat.setValue(d_rigid.getValue().getOrientation());
    }

    void on_validation(core::TaskEvent_TaskValidation*) override {
        on_modification(nullptr);
    }
};

}
