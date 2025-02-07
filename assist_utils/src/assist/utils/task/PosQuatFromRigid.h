#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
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
        installTask("Compute", std::bind(&PosQuatFromRigid::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_rigid,&d_position,&d_quat}))
        .addInputs(core::TaskInput_OnModification::create({&d_rigid}))
        .addInputs(core::TaskInput_OnTaskValidation::create());
	}

    virtual void execute(core::TaskEvent* ) {
		d_position.setValue(d_rigid.getValue().getCenter());
		d_quat.setValue(d_rigid.getValue().getOrientation());
	}
};

}
