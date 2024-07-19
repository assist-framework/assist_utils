#include <assist/utils/task/CentroidCalculation.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int CentroidCalculationClass = core::RegisterObject("CentroidCalculation")
.add_task<CentroidCalculation>();

}

