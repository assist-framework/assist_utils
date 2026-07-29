#include <assist/utils/task/NotEngine.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int NotEngineClass = core::ObjectFactory::RegisterObject()
.add<RealImpl>("NotEngine: Inverts a boolean input and outputs the result.")
.add<AccessorRealImpl>("NotEngine: Inverts a boolean input and outputs the result.")
.add<NotEngine>("NotEngine: Inverts a boolean input and outputs the result.")
.add<PrintSignal>("PrintSignal: prints a message when any signal is received.")
.add<InOutEngine>("InOutEngine: Propagates a boolean InOut value.")
.add<BlockEngine>("BlockEngine: Block example (containing several nodes")
.add<InternalTester>("InternalTester : Tests that internal signal works")
.add<ConnectionTester>("ConnectionTester: Meant to test all connections");

}
