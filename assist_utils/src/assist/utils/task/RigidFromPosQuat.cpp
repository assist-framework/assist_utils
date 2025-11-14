#include <assist/utils/task/RigidFromPosQuat.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int RigidFromPosQuatClass = core::RegisterObject()
.add_task<RigidFromPosQuat>("RigidFromPosQuat task node: constructs a Rigid3dTypes object from input position and quaternion.");

}

