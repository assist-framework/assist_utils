#include <ros2_utils/RigidFromPosQuat.h>
#include <sofa/core/ObjectFactory.h>

namespace ros2::utils {

int RigidFromPosQuatClass = sofa::core::RegisterObject("RigidFromPosQuat")
.add<RigidFromPosQuat>();

}

