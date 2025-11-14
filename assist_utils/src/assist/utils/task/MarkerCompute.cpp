#include <assist/utils/task/MarkerCompute.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MarkerComputeClass = core::RegisterObject()
.add_task<MarkerCompute>(R"md(
Computes interpolated marker positions between inhale and exhale positions using barycentric coefficients.

**Inputs**
- `markerInhale`: Marker positions at inhale.
- `markerExhale`: Marker positions at exhale.
- `baryCoordIn`: Barycentric coefficients (0..1).

**Outputs**
- `markerDirect`: Interpolated marker positions.
)md");

}

