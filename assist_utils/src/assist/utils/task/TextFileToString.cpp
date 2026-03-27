#include <assist/utils/task/TextFileToString.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int TextFileToStringClass = assist::core::ObjectFactory::RegisterObject()
.add<TextFileToString>("TextFileToString task node: converts a TextFile input into a std::string output.");

}
