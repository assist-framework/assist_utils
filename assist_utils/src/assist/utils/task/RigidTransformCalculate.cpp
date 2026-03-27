#include <assist/utils/task/RigidTransformCalculate.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int RigidTransformCalculateClass = core::ObjectFactory::RegisterObject()
.add<RigidTransformCalculate>("RigidTransformCalculate task node: calculates the relative position and orientation between two Rigid3d inputs.");

}

