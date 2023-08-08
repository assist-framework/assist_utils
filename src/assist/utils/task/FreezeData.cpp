#include <assist/utils/task/FreezeData.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/Vec.h>

namespace assist::utils {

int FreezeDataVec3d = core::RegisterObject("FreezeDataVec3d")
.add_task<FreezeData<std::vector<Vec3d>>>();

}
