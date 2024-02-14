
#include <assist/utils/task/DataExporter.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {
    int DataExporterClass = core::RegisterObject("DataExporter")
            .add_task<DataExporter>();
}
