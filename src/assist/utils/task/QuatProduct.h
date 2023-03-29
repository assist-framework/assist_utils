#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/type/Quat.h>

namespace assist::utils {

class QuatProduct : public core::TaskNode {
public:

    core::DataLinkIn<Quat> d_quat_in_A;
	core::DataLinkIn<Quat> d_quat_in_B;
	core::DataLinkOut<Quat> d_quat_out;

    QuatProduct()
    : d_quat_in_A(initLink(&d_quat_in_A, "in_A", "Input quat"))
    , d_quat_in_B(initLink(&d_quat_in_B, "in_B", "Euler angles"))
    , d_quat_out(initLink(&d_quat_out, "quat_out", "Output quat"))
	{
		d_quat_in_A.addOption(core::LinkOption::REQUIRED);
		d_quat_in_B.addOption(core::LinkOption::REQUIRED);
		d_quat_out.addOption(core::LinkOption::REQUIRED);
    }

	virtual void execute() override
	{
		Quat & q = d_quat_out->beginEdit();

		q = d_quat_in_A->getValue() * d_quat_in_B.getValue();

		d_quat_out->endEdit();
	}
};

}
