#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::utils {

class PosQuatFromRigid : public core::TaskNode {
public:

    core::DataLinkOut<Vector3> d_position;
	core::DataLinkOut<Quat> d_quat;

	core::DataLinkIn<Rigid3dTypes> d_rigid;

    PosQuatFromRigid()
    : d_position(initLink(&d_position, "position", "Input positions"))
    , d_quat(initLink(&d_quat, "quat", "Input quat"))
    , d_rigid(initLink(&d_rigid, "rigid", "Output quat"))
	{
        installTask(std::bind(&PosQuatFromRigid::execute,this))
				.addRequirements<core::TaskRequirement_Connected>({&d_rigid,&d_position,&d_quat})
				.addInputs<core::TaskInput_OnEvent<core::TaskEvent_Modification> >({&d_rigid})
				.addInputs<core::TaskInput_OnTaskValidation>();
	}

	virtual void execute()
	{
		d_position.setValue(d_rigid.getValue().getCenter());
		d_quat.setValue(d_rigid.getValue().getOrientation());
	}
};

}
