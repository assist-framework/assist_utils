#include <assist/core/model/Base.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/model/nodes/DataNode.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/FileName.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/type/vector.h>
#include <assist/core/type/DataListOption.h>
#include <assist/core/type/TextFile.h>
#include <assist/utils/data/Button.h>

namespace assist::utils {

int ButtonClass = assist::core::RegisterObject()
.add_data<Button>(R"(* The `Button` class provides a simple utility object identified by a
                 * customizable name. It offers basic setters and getters for the button’s
                 * label, and defines minimal stream operators for integration within the
                 * framework’s data handling system.)");
}
