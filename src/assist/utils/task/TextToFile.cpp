#include <assist/utils/task/TextToFile.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int TextToFileClass = assist::core::RegisterObject("Simple component embedding a DataTerminal. All commands are redirected to python interpretor")
.add_task<TextToFile>();

}
