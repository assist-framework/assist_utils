#include <assist/utils/task/QuatProduct.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int QuatProductClass = core::RegisterObject()
.add_task<QuatProduct>("QuatProduct task node: multiplies two quaternions to produce an output quaternion.");

}

