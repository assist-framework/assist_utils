#pragma once

#include <sofa/core/objectmodel/BaseObject.h>
#include <ros2_utils/RangeData.h>
#include <sofa/core/objectmodel/DataCallback.h>
#include <sofa/type/Quat.h>

namespace ros2::utils {

class QuatFromEuler : public sofa::core::objectmodel::BaseObject {
public:

    SOFA_CLASS(QuatFromEuler,sofa::core::objectmodel::BaseObject);

    sofa::Data<Range3> d_euler;
    sofa::Data<sofa::type::Quat> d_quat;

    sofa::core::objectmodel::DataCallback c_euler;

    QuatFromEuler()
    : d_euler(initData(&d_euler, Range3(Range3::Value(0,0,0),180,-180,0.1), "euler", "Euler angles"))
    , d_quat(initData(&d_quat, sofa::type::Quat(), "quat", "Output quat",sofa::core::objectmodel::OUT)) {
        c_euler.addInput(&d_euler);
        c_euler.addCallback([=]() {
            sofa::type::Quat & q = *d_quat.beginEdit();

            q = sofa::type::Quat::fromEuler(d_euler.getValue()[0] * M_PI / 180.0,
                                            d_euler.getValue()[1] * M_PI / 180.0,
                                            d_euler.getValue()[2] * M_PI / 180.0);

            d_quat.endEdit();
        });
    }
};

}
