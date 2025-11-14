#include <assist/utils/task/TrajectoryGeneration.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int TrajectoryGenerationClass = core::RegisterObject()
.add_task<TrajectoryGeneration>("TrajectoryGeneration task node: generates tumor points along a cone-shaped trajectory from skin to liver start points, optionally saving to file.");

}

