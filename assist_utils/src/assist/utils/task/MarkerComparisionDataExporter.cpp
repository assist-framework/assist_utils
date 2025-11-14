
#include <assist/utils/task/MarkerComparisionDataExporter.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MarkerComparisionDataExporterClass = core::RegisterObject()
.add_task<MarkerComparisionDataExporter>("Exports clicked vs processed marker positions and computes per-marker errors.");

}
