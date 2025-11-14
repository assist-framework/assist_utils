#include <assist/utils/task/RigidTransformCalculate.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int RigidTransformCalculateClass = core::RegisterObject()
.add_task<RigidTransformCalculate>("RigidTransformCalculate task node: calculates the relative position and orientation between two Rigid3d inputs.");

}

