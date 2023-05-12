#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::utils {

class RigidFromPosQuat : public core::TaskNode {
public:

    core::DataLinkIn<Vector3> d_position;
	core::DataLinkIn<Quat> d_quat;

	core::DataLinkOut<Rigid3dTypes> d_rigid;

    RigidFromPosQuat()
    : d_position(initLink(&d_position, "position", "Input positions"))
    , d_quat(initLink(&d_quat, "quat", "Input quat"))
    , d_rigid(initLink(&d_rigid, "rigid", "Output quat"))
	{
        installTask({ &d_position, &d_quat}, std::bind(&RigidFromPosQuat::execute,this))
                .addPolicy<core::TaskPolicy_Required>(std::list<core::BaseLink*>{&d_rigid});
    }

	virtual void execute()
	{
        Rigid3dTypes & r = d_rigid.beginEdit();

        r.getCenter() = d_position.getValue();
        r.getOrientation() = d_quat.getValue();

        d_rigid.endEdit();
	}
};

}
