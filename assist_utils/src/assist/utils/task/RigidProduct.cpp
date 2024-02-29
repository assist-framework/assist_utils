#include <assist/utils/task/RigidProduct.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int RigidProductClass = core::RegisterObject("RigidProduct")
.add_task<RigidProduct>();

}

