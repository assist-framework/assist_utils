#include <assist/utils/task/MeshTransformation.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MeshTransformationClass = core::RegisterObject("MeshTransformation")
.add_task<MeshTransformation>();

}

