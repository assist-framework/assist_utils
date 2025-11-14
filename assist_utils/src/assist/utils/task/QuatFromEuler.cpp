#include <assist/utils/task/QuatFromEuler.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int QuatFromEulerClass = core::RegisterObject()
.add_task<QuatFromEuler>("QuatFromEuler task node: converts a Vec3d of Euler angles (degrees) into a quaternion output.");

}

