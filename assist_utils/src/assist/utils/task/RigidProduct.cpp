#include <assist/utils/task/RigidProduct.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int RigidProductClass = core::ObjectFactory::RegisterObject()
.add<RigidProduct>("RigidProduct task node: multiplies two Rigid3d inputs to produce an output, with optional inversion of each input.");

}

