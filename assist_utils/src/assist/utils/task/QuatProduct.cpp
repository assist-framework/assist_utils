#include <assist/utils/task/QuatProduct.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int QuatProductClass = core::ObjectFactory::RegisterObject()
.add<QuatProduct>("QuatProduct task node: multiplies two quaternions to produce an output quaternion.");

}

