#include <ros2/utils/task/QuatFromEuler.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::utils {

int QuatFromEulerClass = flow::RegisterObject("QuatFromEuler")
.add<QuatFromEuler>();

}

