#pragma once

#include <ros2/flow/BaseObject.h>
#include <ros2_utils/RangeData.h>
#include <ros2/flow/DataCallback.h>
#include <ros2/flow/type/Quat.h>

namespace ros2::utils {

template<int SIZE>
class ButtonFilter : public flow::BaseObject {
public:

    typedef flow::Vec<SIZE,double> Joint;

    Data<bool> d_button;
    Data<Joint> d_jointIn;
    Data<Joint> d_jointOut;

    DataCallback c_data;

    ButtonFilter()
    : d_button(initData(&d_button, "button", "Button to activate"))
    , d_jointIn(initData(&d_jointIn, "in", "In Data"))
    , d_jointOut(initData(&d_jointOut, "out", "Out Data")) {
        d_jointIn.setOption(flow::DataOption::IN);
        d_jointOut.setOption(flow::DataOption::OUT);

        c_data.addInput(&d_jointIn);
        c_data.addCallback([=]() {
            if (d_button.getValue())
                d_jointOut.setValue(d_jointIn.getValue());
        });
    }
};

}
