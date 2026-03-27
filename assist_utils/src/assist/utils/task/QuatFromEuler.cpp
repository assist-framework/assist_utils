#include <assist/utils/task/QuatFromEuler.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int QuatFromEulerClass = core::ObjectFactory::RegisterObject()
.add<QuatFromEuler>("QuatFromEuler task node: converts a Vec3d of Euler angles (degrees) into a quaternion output.");

}

