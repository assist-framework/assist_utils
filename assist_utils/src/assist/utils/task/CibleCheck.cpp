#include <assist/utils/task/CibleCheck.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int CibleCheckClass = core::RegisterObject()
.add_task<CibleCheck>(R"md(
Checks if the first point of `cible` is within `threshold` distance from `target`.

**Inputs**
- `cible`: Reference points vector.
- `target`: Target point to compare.
- `threshold`: Maximum allowed distance.
- `skinTrajDone`: Flag indicating trajectory completion.

**Outputs**
- `difference`: Computed distance between first `cible` point and `target`.
- `switch`: True if distance <= threshold and trajectory done.
)md");

}

