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

int PointSelectorClass = assist::core::RegisterObject("PointSelector")
.add_data<PointSelector>();
}
