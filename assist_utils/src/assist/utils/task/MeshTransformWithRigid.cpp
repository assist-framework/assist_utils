#include <assist/utils/task/MeshTransformWithRigid.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MeshTransformWithRigidClass = core::RegisterObject()
.add_task<MeshTransformWithRigid>(R"md(
Applies a rigid transformation to an input mesh.

**Inputs**
- `meshIn`: Mesh vertices to transform.
- `rigid`: Rigid transformation (rotation + translation).

**Outputs**
- `meshOut`: Transformed mesh vertices.
)md");

}

