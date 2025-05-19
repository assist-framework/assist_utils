#include <assist/utils/task/MeshDifferencesLiver.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MeshDifferencesLiverClass = core::RegisterObject("MeshDifferencesLiver")
.add_task<MeshDifferencesLiver>();

}

