#include <assist/utils/task/MarkerCompute.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MarkerComputeClass = core::RegisterObject("MarkerCompute")
.add_task<MarkerCompute>();

}

