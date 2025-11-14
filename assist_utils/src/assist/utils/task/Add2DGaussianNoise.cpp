#include <assist/utils/task/Add2DGaussianNoise.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int Add2DGaussianNoise_class = core::RegisterObject()
.add_task<Add2DGaussianNoise>("Add2DGaussianNoise: adds Gaussian noise to a vector of 2D points with configurable mean and standard deviation.");

}
