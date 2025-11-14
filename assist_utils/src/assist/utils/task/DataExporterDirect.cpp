
#include <assist/utils/task/DataExporterDirect.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int DataExporterDirectClass = core::RegisterObject()
.add_task<DataExporterDirect>("Exports 3D tip positions, needle orientations, and errors to files when triggered by a scheduler signal.");

}
