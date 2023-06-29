#include <assist/utils/task/PosQuatFromRigid.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int PosQuatFromRigidClass = core::RegisterObject("PosQuatFromRigid")
.add_task<PosQuatFromRigid>();

}

