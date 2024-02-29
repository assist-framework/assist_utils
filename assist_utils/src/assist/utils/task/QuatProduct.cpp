#include <assist/utils/task/QuatProduct.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int QuatProductClass = core::RegisterObject("QuatProduct")
.add_task<QuatProduct>();

}

