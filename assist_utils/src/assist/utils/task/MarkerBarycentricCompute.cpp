#include <assist/utils/task/MarkerBarycentricCompute.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MarkerBarycentricComputeClass = core::RegisterObject()
.add_task<MarkerBarycentricCompute>("Computes barycentric coordinates of markers relative to inhale and exhale marker sets.");

}

