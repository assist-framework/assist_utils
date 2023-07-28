#include <assist/utils/task/VectorToOrthonormalBasis.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int VectorToOrthonormalBasisClass = core::RegisterObject("VectorToOrthonormalBasis")
.add_task<VectorToOrthonormalBasis>();


}
