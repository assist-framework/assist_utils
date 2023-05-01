#include <assist/utils/task/Add2DGaussianNoise.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int Add2DGaussianNoise_class = core::RegisterObject("Add2DGaussianNoise")
.add_task<Add2DGaussianNoise>();

}
