#include <ros2_utils/ButtonFilter.h>
#include <sofa/core/ObjectFactory.h>

namespace ros2::utils {

int ButtonFilterClass = sofa::core::RegisterObject("ButtonFilter")
.add<ButtonFilter<6>>()
.add<ButtonFilter<7>>();

}

