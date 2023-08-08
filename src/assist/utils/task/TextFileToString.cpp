#include <assist/utils/task/TextFileToString.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int TextFileToStringClass = assist::core::RegisterObject("Simple component embedding a DataTerminal. All commands are redirected to python interpretor")
.add_task<TextFileToString>();

}
