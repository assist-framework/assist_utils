
#include <assist/utils/task/DataExporter.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int DataExporterClass = core::RegisterObject()
.add_task<DataExporter>("DataExporter: exports position, angular, stress, and marker difference data to files when triggered.");

}
