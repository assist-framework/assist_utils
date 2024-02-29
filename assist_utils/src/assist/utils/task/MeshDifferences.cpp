#include <assist/utils/task/MeshDifferences.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MeshDifferencesClass = core::RegisterObject("MeshDifferences")
.add_task<MeshDifferences>();

}

