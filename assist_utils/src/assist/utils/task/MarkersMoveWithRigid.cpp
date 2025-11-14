#include <assist/utils/task/MarkersMoveWithRigid.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MarkersMoveWithRigidClass = core::RegisterObject()
.add_task<MarkersMoveWithRigid>(R"md(
Computes relative positions of markers based on initial rigid pose,
then updates marker positions according to the current rigid pose of the robot's end-effector.

**Inputs**
- `d_markersIn`: Original marker positions
- `d_init`: Flag to initialize relative positions
- `d_RobotEEF`: Current rigid end-effector pose
- `d_RobotEEFInit`: Initial rigid end-effector pose

**Outputs**
- `d_markersOut`: Transformed marker positions
)md");

}

