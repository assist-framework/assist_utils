#include <assist/utils/task/TransformationMatrixMultiplication.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int TransformationMatrixMultiplicationClass = core::ObjectFactory::RegisterObject()
.add<TransformationMatrixMultiplication>("TransformationMatrixMultiplication: multiplies two 4x4 matrices and outputs the resulting matrix.");

}

