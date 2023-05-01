#include <assist/utils/task/QuatFromEuler.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int QuatFromEulerClass = core::RegisterObject("QuatFromEuler")
.add_task<QuatFromEuler>();

}

