#include <assist/utils/task/MeshTransformWithRigid.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MeshTransformWithRigidClass = core::RegisterObject("MeshTransformWithRigid")
.add_task<MeshTransformWithRigid>();

}

