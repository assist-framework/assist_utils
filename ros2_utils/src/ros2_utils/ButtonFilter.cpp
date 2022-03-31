#include <ros2_utils/ButtonFilter.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::utils {

int ButtonFilterClass = flow::RegisterObject("ButtonFilter")
.add<ButtonFilter<6>>()
.add<ButtonFilter<7>>();

}

