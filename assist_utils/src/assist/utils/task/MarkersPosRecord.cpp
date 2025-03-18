#include <assist/utils/task/MarkersPosRecord.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MarkersPosRecordClass = core::RegisterObject("MarkersPosRecord")
.add_task<MarkersPosRecord>();

}

