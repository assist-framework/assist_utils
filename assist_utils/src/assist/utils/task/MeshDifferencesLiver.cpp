#include <assist/utils/task/MeshDifferencesLiver.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MeshDifferencesLiverClass = core::RegisterObject()
.add_task<MeshDifferencesLiver>(R"md(
Computes average differences between liver surfaces and volumes for respiratory cycles.
Records results to file when cycles complete.

**Inputs**
- `Surface_1`, `Surface_2`: Surface meshes.
- `Liver_1`, `Liver_2`: Liver volume meshes.
- `Inspiration`, `Expiration`: Flags indicating respiratory cycle.
- `filePath`: Optional path to save results.

**Outputs**
- `avgdiffSurface`: Average surface difference.
- `avgdiffVolumes`: Average volume difference.
)md");

}

