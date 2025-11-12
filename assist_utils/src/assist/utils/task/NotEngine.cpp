#include <assist/utils/task/NotEngine.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int NotEngineClass = core::RegisterObject("NotEngine")
.add_node<NotEngine>()
.add_task<PrintSignal>()
.add_task<InOutEngine>();

}
