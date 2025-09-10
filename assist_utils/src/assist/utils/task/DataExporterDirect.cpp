
#include <assist/utils/task/DataExporterDirect.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {
    int DataExporterDirectClass = core::RegisterObject("DataExporterDirect")
            .add_task<DataExporterDirect>();
}
