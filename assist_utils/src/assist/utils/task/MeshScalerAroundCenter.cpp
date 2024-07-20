#include <assist/utils/task/MeshScalerAroundCenter.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MeshScalerAroundCenterClass = core::RegisterObject("MeshScalerAroundCenter")
.add_task<MeshScalerAroundCenter>();

}

