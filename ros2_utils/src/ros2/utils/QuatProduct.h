#pragma once

#include <ros2/flow/BaseObject.h>
#include <ros2/flow/data/RangeData.h>
#include <ros2/flow/data/DataCallback.h>
#include <ros2/flow/type/Quat.h>

namespace ros2::utils {

class QuatProduct : public flow::BaseObject {
public:

    Data<Quat> d_quat_in;
    Data<flow::Range3> d_euler;
    Data<Quat> d_quat_out;
    DataCallback c_euler;
    QuatProduct()
    : d_quat_in(initData(&d_quat_in, "quat_in", "Input quat"))
    , d_euler(initData(&d_euler, flow::Range3(flow::Range3::Value(0,0,0),180,-180,0.1), "euler", "Euler angles"))
    , d_quat_out(initData(&d_quat_out, "quat_out", "Output quat")) {
        d_quat_out.setOption(flow::DataOption::OUT);
        d_quat_in.setOption(flow::DataOption::IN);
        c_euler.addInputs({&d_euler,&d_quat_in});
        c_euler.addCallback([=]() {
            Quat & q = *d_quat_out.beginEdit();

            q = d_quat_in.getValue() * Quat::fromEuler(d_euler.getValue()[0] * M_PI / 180.0,
                                                       d_euler.getValue()[1] * M_PI / 180.0,
                                                       d_euler.getValue()[2] * M_PI / 180.0);

            d_quat_out.endEdit();
        });
    }
};

}
