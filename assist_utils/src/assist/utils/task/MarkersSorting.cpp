#include <assist/utils/task/MarkersSorting.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MarkersSortingClass = core::RegisterObject()
.add_task<MarkersSorting>("MarkersSorting: sorts a vector of markers based on the provided index vector.");

}

