#include <assist/utils/task/AddToVector.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/RigidTypes.h>

namespace assist::utils {

int AddToVectorClass = core::RegisterObject("AddToVector")
.add_task<AddToVector<Vec3d>>()
.add_task<AddToVector<std::vector<Vec3d>>>()
.add_task<AddToVector<Rigid3d>>()
;

}
