#pragma once

#include <ros2/flow/BaseObject.h>
#include <ros2/flow/data/RangeData.h>
#include <ros2/flow/data/DataCallback.h>
#include <ros2/flow/type/Quat.h>

namespace ros2::utils {

class QuatFromEuler : public flow::BaseObject {
public:

    Data<flow::Range3> d_euler;
    Data<Quat> d_quat;

    DataCallback c_euler;

    QuatFromEuler()
    : d_euler(initData(&d_euler, flow::Range3(flow::Range3::Value(0,0,0),180,-180,0.1), "euler", "Euler angles"))
    , d_quat(initData(&d_quat, "quat", "Output quat")) {
        d_quat.setOption(flow::DataOption::OUT);

        c_euler.addInput(&d_euler);
        c_euler.addCallback([=]() {
            Quat & q = *d_quat.beginEdit();

            q = Quat::fromEuler(d_euler.getValue()[0] * M_PI / 180.0,
                                d_euler.getValue()[1] * M_PI / 180.0,
                                d_euler.getValue()[2] * M_PI / 180.0);

            d_quat.endEdit();
        });
    }
};

}
