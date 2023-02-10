#pragma once

#include <ros2/flow/model/Base.h>
#include <ros2/flow/model/TaskNode.h>
#include <ros2/flow/model/Links.h>
#include <ros2/flow/type/Quat.h>

namespace ros2::utils {

class QuatFromEuler : public flow::TaskNode {
public:

    flow::DataLinkIn<Vec3d> d_euler;
	flow::DataLinkOut<Quat> d_quat;

    QuatFromEuler()
    : d_euler(initLink(&d_euler,  "euler", "Euler angles"))
    , d_quat(initLink(&d_quat, "quat", "Output quat"))
	{
        d_quat.addOption(flow::LinkOption::REQUIRED);
		d_euler.addOption(flow::LinkOption::REQUIRED);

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
