#include <assist/utils/task/CibleCheck.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int CibleCheckClass = core::RegisterObject("CibleCheck")
.add_task<CibleCheck>();

}

