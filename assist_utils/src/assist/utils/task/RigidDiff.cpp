#include <assist/utils/task/RigidDiff.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int RigidDiffClass = core::RegisterObject("RigidDiff")
.add_task<RigidDiff>();

}

