#include <assist/utils/task/SampleData.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {
int SampleDataClass = core::ObjectFactory::RegisterObject()
    .add<SampleData<bool>>("Sample a boolean on a signal and hold it between events.");
}
