#include <assist/utils/task/RespiratorySimulator.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int RespiratorySimulatorClass = core::RegisterObject("RespiratorySimulator")
.add_task<RespiratorySimulator>();

}

