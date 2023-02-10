#include <ros2/utils/task/Add2DGaussianNoise.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::utils {

int Add2DGaussianNoise_class = flow::RegisterObject("Add2DGaussianNoise")
.add<Add2DGaussianNoise>();

}
