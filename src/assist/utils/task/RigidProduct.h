#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::utils {

class RigidProduct : public core::TaskNode {
public:

    core::DataLinkIn <Rigid3d> d_rigid_in_A;
	core::DataLinkIn <Rigid3d> d_rigid_in_B;
	core::DataLinkOut<Rigid3d> d_rigid_out;

    RigidProduct()
    : d_rigid_in_A(initLink(&d_rigid_in_A, "in_A", "Input quat"))
    , d_rigid_in_B(initLink(&d_rigid_in_B, "in_B", "Euler angles"))
    , d_rigid_out(initLink(&d_rigid_out, "rigid_out", "Output quat"))
	{
        installTask( std::bind(&RigidProduct::execute,this))
				.addRequirements<core::TaskRequirement_Connected>({&d_rigid_in_A,&d_rigid_in_B,&d_rigid_out})
				.addInputs<core::TaskInput_OnEvent<core::TaskEvent_Modification> >({&d_rigid_in_A,&d_rigid_in_B})
				.addInputs<core::TaskInput_OnTaskValidation >();
    }

	virtual void execute()
	{
        Rigid3d & q = d_rigid_out.beginEdit();

        q = d_rigid_in_A.getValue() * d_rigid_in_B.getValue();

        d_rigid_out.endEdit();
	}
};

}
