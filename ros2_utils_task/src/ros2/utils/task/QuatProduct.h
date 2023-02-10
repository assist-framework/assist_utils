#pragma once

#include <ros2/flow/model/Base.h>
#include <ros2/flow/model/TaskNode.h>
#include <ros2/flow/type/Quat.h>

namespace ros2::utils {

class QuatProduct : public flow::TaskNode {
public:

    flow::DataLinkIn<Quat> d_quat_in_A;
	flow::DataLinkIn<Quat> d_quat_in_B;
	flow::DataLinkOut<Quat> d_quat_out;

    QuatProduct()
    : d_quat_in_A(initLink(&d_quat_in_A, "in_A", "Input quat"))
    , d_quat_in_B(initLink(&d_quat_in_B, "in_B", "Euler angles"))
    , d_quat_out(initLink(&d_quat_out, "quat_out", "Output quat"))
	{
		d_quat_in_A.addOption(flow::LinkOption::REQUIRED);
		d_quat_in_B.addOption(flow::LinkOption::REQUIRED);
		d_quat_out.addOption(flow::LinkOption::REQUIRED);
    }

	virtual void execute() override
	{
		Quat & q = d_quat_out->beginEdit();

		q = d_quat_in_A->getValue() * d_quat_in_B.getValue();

		d_quat_out->endEdit();
	}
};

}
