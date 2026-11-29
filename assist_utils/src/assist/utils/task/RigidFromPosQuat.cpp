#include <assist/utils/task/RigidFromPosQuat.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int RigidFromPosQuatClass = core::ObjectFactory::RegisterObject()
    .add<RigidFromPosQuat>("Compose a rigid transform from position and quaternion inputs.");

} // namespace assist::utils
