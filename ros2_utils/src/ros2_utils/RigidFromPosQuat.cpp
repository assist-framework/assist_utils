#include <ros2_utils/RigidFromPosQuat.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::utils {

int RigidFromPosQuatClass = flow::RegisterObject("RigidFromPosQuat")
.add<RigidFromPosQuat>();

}

