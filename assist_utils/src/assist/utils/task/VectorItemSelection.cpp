#include <assist/utils/task/VectorItemSelection.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/RigidTypes.h>

namespace assist::utils {

int VectorItemSelectionClass = core::RegisterTemplateObject("VectorItemSelection: selects a single element or a single-element vector from an input vector based on the specified index.")
.add_task<VectorItemSelection<Vec3d>>()
.add_task<VectorItemSelection<std::vector<Vec3d>>>()
.add_task<VectorItemSelection<Rigid3d>>()
;

}
