#include <assist/utils/task/PosQuatFromRigid.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int PosQuatFromRigidClass = core::RegisterObject()
.add_task<PosQuatFromRigid>("PosQuatFromRigid task node: extracts the position and quaternion from a Rigid3d input.");

}

