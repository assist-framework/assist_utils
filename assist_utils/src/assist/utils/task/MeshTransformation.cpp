#include <assist/utils/task/MeshTransformation.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MeshTransformationClass = core::RegisterObject()
.add_task<MeshTransformation>(R"md(
Applies a 4x4 transformation matrix to each vertex of the input mesh.

**Inputs**
- `mesh1`: Original mesh to transform.
- `transformationMatrix`: 4x4 transformation matrix.

**Outputs**
- `mesh2`: Transformed mesh.
)md");

}

