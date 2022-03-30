#pragma once

#include <sofa/core/objectmodel/BaseObject.h>
#include <ros2_utils/RangeData.h>
#include <sofa/core/objectmodel/DataCallback.h>
#include <sofa/type/Quat.h>

namespace ros2::utils {

template<int SIZE>
class ButtonFilter : public sofa::core::objectmodel::BaseObject {
public:

    SOFA_CLASS(ButtonFilter,sofa::core::objectmodel::BaseObject);

    typedef sofa::type::Vec<SIZE,double> Joint;

    sofa::Data<bool> d_button;
    sofa::Data<Joint> d_jointIn;
    sofa::Data<Joint> d_jointOut;

    sofa::core::objectmodel::DataCallback c_data;

    ButtonFilter()
    : d_button(initData(&d_button, "button", "Button to activate"))
    , d_jointIn(initData(&d_jointIn, "in", "In Data",sofa::core::objectmodel::DataOption::IN))
    , d_jointOut(initData(&d_jointOut, "out", "Out Data",sofa::core::objectmodel::DataOption::OUT)) {
        c_data.addInput(&d_jointIn);
        c_data.addCallback([=]() {
            if (d_button.getValue())
                d_jointOut.setValue(d_jointIn.getValue());
        });
    }
};

}
