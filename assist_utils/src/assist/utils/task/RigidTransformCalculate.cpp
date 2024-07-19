#include <assist/utils/task/RigidTransformCalculate.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int RigidTransformCalculateClass = core::RegisterObject("RigidTransformCalculate")
.add_task<RigidTransformCalculate>();

}

