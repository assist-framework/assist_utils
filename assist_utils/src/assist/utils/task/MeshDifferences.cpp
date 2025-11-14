#include <assist/utils/task/MeshDifferences.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MeshDifferencesClass = core::RegisterObject()
.add_task<MeshDifferences>(R"md(
Computes positional differences between two 3D meshes and the distance to a target point.

**Tasks**
- **Compute**: Calculates the average vertex-to-vertex distance between two meshes of equal size.
- **Compute2**: Calculates the distance between the first vertex of the first mesh and a target point.

**Inputs**
- `mesh1`, `mesh2`: Two 3D meshes represented as lists of points.
- `cible`: Target point in space.

**Outputs**
- `avg_diff`: Average positional difference.
- `error_tip_target`: Distance between the first vertex and target.
- `size`: Number of vertices in the mesh.
)md");

}

