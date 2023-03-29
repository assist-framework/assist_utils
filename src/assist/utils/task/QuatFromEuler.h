#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/model/Links.h>
#include <assist/core/type/Quat.h>

namespace assist::utils {

class QuatFromEuler : public core::TaskNode {
public:

    core::DataLinkIn<Vec3d> d_euler;
	core::DataLinkOut<Quat> d_quat;

    QuatFromEuler()
    : d_euler(initLink(&d_euler,  "euler", "Euler angles"))
    , d_quat(initLink(&d_quat, "quat", "Output quat"))
	{
        d_quat.addOption(core::LinkOption::REQUIRED);
		d_euler.addOption(core::LinkOption::REQUIRED);

    }

	virtual void execute() override
	{
		Quat & q = d_quat->beginEdit();

		q = Quat::fromEuler(d_euler.getValue()[0] * M_PI / 180.0,
							d_euler.getValue()[1] * M_PI / 180.0,
							d_euler.getValue()[2] * M_PI / 180.0);

		d_quat->endEdit();
	}
};

}
