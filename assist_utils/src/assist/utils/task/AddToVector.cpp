#include <assist/utils/task/AddToVector.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/RigidTypes.h>

namespace assist::utils {

int AddToVectorClass = core::RegisterTemplateObject(R"md(
Implements three independent tasks to manipulate a vector:

- **add**: Appends the current input element to the output vector.
- **clear**: Removes all elements from the output vector.
- **clear_and_add**: Clears the output vector, then appends the input element.

This node reacts to generic signals to trigger each operation.
)md")
.add_task<AddToVector<Vec3d>>()
.add_task<AddToVector<std::vector<Vec3d>>>()
.add_task<AddToVector<Rigid3d>>()
;

}
