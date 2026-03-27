#include <assist/utils/UtilsWidget.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/core/components/RTScheduler.h>

namespace assist::utils {

int invsimyCLASS = assist::visual::WidgetFactory::RegisterObject()
.add<ButtonWidget>()
// .add<PointSelectorWidget>()
// .add<AngleSelectorWidget>()
;

}

