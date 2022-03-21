#include <ros2_utils/QuatFromEuler.h>
#include <sofa/core/ObjectFactory.h>

namespace ros2::utils {

int QuatFromEulerClass = sofa::core::RegisterObject("QuatFromEuler")
.add<QuatFromEuler>();

}

