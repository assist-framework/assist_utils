#pragma once

#include <ros2/flow/model/Base.h>
#include <ros2/flow/model/TaskNode.h>
#include <ros2/flow/type/Quat.h>
#include <ros2/flow/type/RigidTypes.h>

namespace ros2::utils {

class RigidFromPosQuat : public flow::TaskNode {
public:

    flow::DataLinkIn<Vector3> d_position;
	flow::DataLinkIn<Quat> d_quat;

	flow::DataLinkOut<Rigid3dTypes> d_rigid;

    RigidFromPosQuat()
    : d_position(initLink(&d_position, "position", "Input positions"))
    , d_quat(initLink(&d_quat, "quat", "Input quat"))
    , d_rigid(initLink(&d_rigid, "rigid", "Output quat"))
	{
		d_position.addOption(flow::LinkOption::REQUIRED);
		d_quat.addOption(flow::LinkOption::REQUIRED);
        d_rigid.addOption(flow::LinkOption::REQUIRED);
    }

	virtual void execute() override
	{
		Rigid3dTypes & r = d_rigid->beginEdit();

		r.getCenter() = d_position->getValue();
		r.getOrientation() = d_quat->getValue();

		d_rigid->endEdit();
	}
};

}
