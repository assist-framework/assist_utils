#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/type/Quat.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::utils {

class QuatFromEuler : public core::TaskNode {
public:

    core::DataLinkIn<Vec3d> d_euler;
	core::DataLinkOut<Quat> d_quat;

    QuatFromEuler()
    : d_euler(initLink(&d_euler,  "euler", "Euler angles"))
    , d_quat(initLink(&d_quat, "quat", "Output quat"))
	{
        installTask("Compute", std::bind(&QuatFromEuler::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_euler,&d_quat}))
        .addInputs(core::TaskInput_OnModification::create({&d_euler}))
        .addInputs(core::TaskInput_OnTaskValidation::create());
    }

    virtual void execute(core::TaskEvent *) {
        Quat & q = d_quat.beginEdit();

		q = Quat::fromEuler(d_euler.getValue()[0] * M_PI / 180.0,
							d_euler.getValue()[1] * M_PI / 180.0,
							d_euler.getValue()[2] * M_PI / 180.0);

        d_quat.endEdit();
	}
};

}
