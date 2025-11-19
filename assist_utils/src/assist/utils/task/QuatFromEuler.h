#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/type/Quat.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::utils {

class QuatFromEuler : public core::SimpleTaskNode
                    , public core::TaskPolicy<core::TaskRequirement_Connected,core::TaskInput_OnModification,core::TaskInput_OnTaskValidation> {
public:

    core::DataLinkIn<Vec3d> d_euler;
    core::DataLinkOut<Quat> d_quat;

    QuatFromEuler()
        : d_euler(_init("euler", "Input Euler angles in degrees"))
        , d_quat(_init("quat", "Output quaternion converted from Euler angles"))
    {
        addRequirementsConnected({&d_euler, &d_quat});
        addInputModification({&d_euler});
    }

    void on_modification(core::TaskEvent_Modification*) override {
        Quat & q = d_quat.beginEdit();
        const Vec3d & e = d_euler.getValue();

        q = Quat::fromEuler(
            e[0] * M_PI / 180.0,
            e[1] * M_PI / 180.0,
            e[2] * M_PI / 180.0
        );

        d_quat.endEdit();
    }

    void on_validation(core::TaskEvent_TaskValidation*) override {
        on_modification(nullptr);
    }
};

}
