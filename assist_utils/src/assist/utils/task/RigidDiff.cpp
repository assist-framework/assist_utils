#include <assist/utils/task/RigidDiff.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int RigidDiffClass = core::ObjectFactory::RegisterObject()
.add<RigidDiff>(R"md(
Computes the positional and angular difference between two rigid body transformations.

**Inputs**
- `in_A`, `in_B`: The two rigid transformations to compare.

**Outputs**
- `pos_diff`: Euclidean distance between the centers.
- `angle_diff`: Angular difference (in radians) between the orientations.
)md");

}

