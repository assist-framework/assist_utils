#include <assist/utils/task/MeshTransformationCalculation.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MeshTransformationCalculationClass = core::RegisterObject("MeshTransformationCalculation")
.add_task<MeshTransformationCalculation>();

}

