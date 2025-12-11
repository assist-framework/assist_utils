#include <assist/utils/task/NotEngine.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int NotEngineClass = core::RegisterObject()
.add_node<NotEngine>("NotEngine: Inverts a boolean input and outputs the result.")
.add_task<PrintSignal>("PrintSignal: prints a message when any signal is received.")
.add_task<InOutEngine>("InOutEngine: Propagates a boolean InOut value.")
.add_node<BlockEngine>("BlockEngine: Block example (containing several nodes")
.add_node<InternalTester>("InternalTester : Tests that internal signal works")
.add_node<ConnectionTester>("ConnectionTester: Meant to test all connections");

}
