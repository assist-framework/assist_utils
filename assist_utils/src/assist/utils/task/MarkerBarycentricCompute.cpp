#include <assist/utils/task/MarkerBarycentricCompute.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MarkerBarycentricComputeClass = core::RegisterObject("MarkerBarycentricCompute")
.add_task<MarkerBarycentricCompute>();

}

