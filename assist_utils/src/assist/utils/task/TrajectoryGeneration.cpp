#include <assist/utils/task/TrajectoryGeneration.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int TrajectoryGenerationClass = core::RegisterObject("TrajectoryGeneration")
.add_task<TrajectoryGeneration>();

}

