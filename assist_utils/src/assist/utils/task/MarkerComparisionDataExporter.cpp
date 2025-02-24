
#include <assist/utils/task/MarkerComparisionDataExporter.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {
    int MarkerComparisionDataExporterClass = core::RegisterObject("MarkerComparisionDataExporter")
            .add_task<MarkerComparisionDataExporter>();
}
