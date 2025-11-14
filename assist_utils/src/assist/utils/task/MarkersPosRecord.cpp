#include <assist/utils/task/MarkersPosRecord.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MarkersPosRecordClass = core::RegisterObject()
.add_task<MarkersPosRecord>(R"md(
Records marker positions when confirmation signal is received.

**Inputs**
- `confirmMarkerPos`: Boolean flag to confirm copying.
- `currentMarkerPos`: Current positions of all markers.

**Outputs**
- `markersPosToTrack`: Vector of marker positions to track.
)md");

}

