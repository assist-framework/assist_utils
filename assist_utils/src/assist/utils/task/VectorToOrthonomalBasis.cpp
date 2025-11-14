#include <assist/utils/task/VectorToOrthonormalBasis.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int VectorToOrthonormalBasisClass = core::RegisterObject()
.add_task<VectorToOrthonormalBasis>("VectorToOrthonormalBasis: computes an orthonormal basis from two 3D points and outputs a corresponding Rigid3d.");


}
