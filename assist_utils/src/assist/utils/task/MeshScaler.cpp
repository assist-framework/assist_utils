#include <assist/utils/task/MeshScaler.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MeshScalerClass = core::RegisterObject("MeshScaler")
.add_task<MeshScaler>();

}

