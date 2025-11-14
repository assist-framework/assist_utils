#include <assist/core/model/Base.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/model/nodes/DataNode.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/FileName.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/type/vector.h>
#include <assist/core/type/DataListOption.h>
#include <assist/core/type/TextFile.h>
#include <assist/utils/data/AngleSelector.h>

namespace assist::utils {

int AngleSelectorClass = assist::core::RegisterObject()
.add_data<AngleSelector>(R"(* The `AngleSelector` class extends `Vec3d` to represent a selectable
                 * 3-dimensional angle vector. It provides custom stream operators for
                 * importing and exporting angle values, and registers multiple type
                 * conversions—allowing seamless interoperability with `Vec3d` and
                 * vector-based angle collections. This makes it suitable for flexible
                 * angle manipulation within the framework.)");
}
