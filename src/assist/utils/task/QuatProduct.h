#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/model/TaskPolicy.h>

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
        installTask({ &d_quat_in_A, &d_quat_in_B}, std::bind(&QuatProduct::execute,this))
                .addPolicy<core::TaskPolicy_Required>(std::list<core::BaseLink*>{&d_quat_out});
    }

	virtual void execute()
	{
        Quat & q = d_quat_out.beginEdit();

        q = d_quat_in_A.getValue() * d_quat_in_B.getValue();

        d_quat_out.endEdit();
	}
};

}
