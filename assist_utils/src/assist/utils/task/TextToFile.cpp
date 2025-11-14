#include <assist/utils/task/TextToFile.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int TextToFileClass = assist::core::RegisterObject()
.add_task<TextToFile>("TextToFile task node: converts a double input into a TextFile output when triggered by any signal.");

}
