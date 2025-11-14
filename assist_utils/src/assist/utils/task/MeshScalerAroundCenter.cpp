#include <assist/utils/task/MeshScalerAroundCenter.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MeshScalerAroundCenterClass = core::RegisterObject()
.add_task<MeshScalerAroundCenter>("Scales a mesh around the center of a source mesh's bounding box.");

}

