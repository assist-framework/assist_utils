#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::utils {

class QuatProduct : public core::SimpleTaskNode
                  , public core::TaskPolicy<core::TaskRequirement_Connected,core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
public:

    core::DataLinkIn<Quat> d_quat_in_A;
    core::DataLinkIn<Quat> d_quat_in_B;
    core::DataLinkOut<Quat> d_quat_out;

    QuatProduct()
        : d_quat_in_A(_init("in_A", "First input quaternion"))
        , d_quat_in_B(_init("in_B", "Second input quaternion"))
        , d_quat_out(_init("quat_out", "Output quaternion product"))
    {
        addRequirementsConnected({&d_quat_in_A, &d_quat_in_B, &d_quat_out});
        addInputModification({&d_quat_in_A, &d_quat_in_B});
    }

    void on_modification(core::TaskEvent_Modification *) override {
        Quat & q = d_quat_out.beginEdit();
        q = d_quat_in_A.getValue() * d_quat_in_B.getValue();
        d_quat_out.endEdit();
    }

    void on_validation(core::TaskEvent_TaskValidation * ) override {
        on_modification(nullptr);
    }
};

}
