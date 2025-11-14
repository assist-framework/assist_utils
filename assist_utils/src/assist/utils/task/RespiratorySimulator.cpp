#include <assist/utils/task/RespiratorySimulator.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int RespiratorySimulatorClass = core::RegisterObject()
.add_task<RespiratorySimulator>("RespiratorySimulator task node: simulates respiratory motion on input markers based on amplitude and dx, triggered by scheduler signals.");

}

