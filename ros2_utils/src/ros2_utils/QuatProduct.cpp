#include <ros2_utils/QuatProduct.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::utils {

int QuatProductClass = flow::RegisterObject("QuatProduct")
.add<QuatProduct>();

}

