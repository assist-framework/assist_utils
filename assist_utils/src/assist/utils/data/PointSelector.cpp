#include <assist/core/model/Base.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/model/nodes/DataNode.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/FileName.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/type/vector.h>
#include <assist/core/type/DataListOption.h>
#include <assist/core/type/TextFile.h>
#include <assist/utils/data/PointSelector.h>

namespace assist::utils {

int PointSelectorClass = assist::core::RegisterObject()
.add_data<PointSelector>(R"(* The `PointSelector` class extends `Vec3d` to represent a selectable
                 * 3-component point. It provides custom stream operators for reading and
                 * writing point coordinates, and registers multiple type conversions to
                 * interoperate seamlessly with `Vec3d` and collections of 3D vectors.
                 * This utility class is intended for flexible point selection and
                 * manipulation within the Assist framework.)");
}
