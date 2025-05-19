#include <assist/utils/task/MarkersSorting.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MarkersSortingClass = core::RegisterObject("MarkersSorting")
.add_task<MarkersSorting>();

}

