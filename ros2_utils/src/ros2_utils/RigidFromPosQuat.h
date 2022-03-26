#pragma once

#include <sofa/core/objectmodel/BaseObject.h>
#include <ros2_utils/RangeData.h>
#include <sofa/core/objectmodel/DataCallback.h>
#include <sofa/type/Quat.h>
#include <sofa/type/RigidTypes.h>

namespace ros2::utils {

class RigidFromPosQuat : public sofa::core::objectmodel::BaseObject {
public:

    SOFA_CLASS(RigidFromPosQuat,sofa::core::objectmodel::BaseObject);

    sofa::Data<sofa::type::Vector3> d_position;
    sofa::Data<sofa::type::Quat> d_quat;

    sofa::Data<sofa::type::Rigid3dTypes> d_rigid;

    sofa::core::objectmodel::DataCallback c_rigid;

    RigidFromPosQuat()
    : d_position(initData(&d_position, sofa::type::Vector3(0,0,0), "position", "Input positions"))
    , d_quat(initData(&d_quat, sofa::type::Quat(), "quat", "Input quat"))
    , d_rigid(initData(&d_rigid, sofa::type::Rigid3dTypes(), "rigid", "Output quat",sofa::core::objectmodel::OUT)) {
        c_rigid.addInputs({&d_position,&d_quat});
        c_rigid.addCallback([=]() {
            sofa::type::Rigid3dTypes & r = *d_rigid.beginEdit();

            r.getCenter() = d_position.getValue();
            r.getOrientation() = d_quat.getValue();

            d_rigid.endEdit();
        });
    }
};

}
