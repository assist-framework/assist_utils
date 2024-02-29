#include <assist/utils/task/RigidFromPosQuat.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int RigidFromPosQuatClass = core::RegisterObject("RigidFromPosQuat")
.add_task<RigidFromPosQuat>();

}

