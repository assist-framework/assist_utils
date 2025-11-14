#include <assist/utils/task/MeshScaler.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MeshScalerClass = core::RegisterObject()
.add_task<MeshScaler>(R"md(
Scales a 3D mesh either manually by a factor or automatically to match a target mesh using Hausdorff distance.

**Tasks**
- **ScaleByHausdorffDistance**: Iteratively scales the source mesh to minimize Hausdorff distance to the target.
- **ScaleManual**: Applies a uniform scale factor to all vertices of the source mesh.

**Inputs**
- `mesh`: Source mesh.
- `meshTarget`: Target mesh.
- `distance1`, `distance2`: Optional distances for scaling.
- `scale`: Manual scaling factor.

**Outputs**
- `meshScaled`: Scaled mesh result.
)md");

}

