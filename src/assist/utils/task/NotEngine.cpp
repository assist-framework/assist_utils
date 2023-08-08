#include <assist/utils/task/NotEngine.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int NotEngineClass = core::RegisterObject("NotEngine")
.add_task<NotEngine>();

}
