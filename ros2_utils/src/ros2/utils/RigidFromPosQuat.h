#pragma once

#include <ros2/flow/BaseObject.h>
#include <ros2/utils/RangeData.h>
#include <ros2/flow/data/DataCallback.h>
#include <ros2/flow/type/Quat.h>
#include <ros2/flow/type/RigidTypes.h>

namespace ros2::utils {

class RigidFromPosQuat : public flow::BaseObject {
public:

    Data<Vector3> d_position;
    Data<Quat> d_quat;

    Data<Rigid3dTypes> d_rigid;

    DataCallback c_rigid;

    RigidFromPosQuat()
    : d_position(initData(&d_position, "position", "Input positions"))
    , d_quat(initData(&d_quat, "quat", "Input quat"))
    , d_rigid(initData(&d_rigid, "rigid", "Output quat")) {
        d_rigid.setOption(flow::DataOption::OUT);

        c_rigid.addInputs({&d_position,&d_quat});
        c_rigid.addCallback([=]() {
            Rigid3dTypes & r = *d_rigid.beginEdit();

            r.getCenter() = d_position.getValue();
            r.getOrientation() = d_quat.getValue();

            d_rigid.endEdit();
        });
    }
};

}
