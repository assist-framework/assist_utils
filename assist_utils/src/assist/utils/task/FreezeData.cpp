#include <assist/utils/task/FreezeData.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/Vec.h>

#include <vector>

namespace assist::utils {

static int VectorFreezeDataClass = core::ObjectFactory::RegisterObject()
    .add<FreezeData<std::vector<Vec3d>>>();

} // namespace assist::utils
