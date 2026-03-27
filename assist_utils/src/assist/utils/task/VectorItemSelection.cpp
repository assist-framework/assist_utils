#include <assist/utils/task/VectorItemSelection.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/RigidTypes.h>

namespace assist::utils {

int VectorItemSelectionClass = core::ObjectFactory::RegisterObject()
.add<VectorItemSelection<Vec3d>>()
.add<VectorItemSelection<std::vector<Vec3d>>>()
.add<VectorItemSelection<Rigid3d>>()
;

}
