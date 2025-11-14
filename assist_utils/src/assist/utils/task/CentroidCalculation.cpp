#include <assist/utils/task/CentroidCalculation.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int CentroidCalculationClass = core::RegisterObject()
.add_task<CentroidCalculation>("Computes the centroid of a set of 3D points and returns it as a rigid transform.");

}

