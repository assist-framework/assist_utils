#include <assist/utils/task/TransformationMatrixMultiplication.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int TransformationMatrixMultiplicationClass = core::RegisterObject("TransformationMatrixMultiplication")
.add_task<TransformationMatrixMultiplication>();

}

