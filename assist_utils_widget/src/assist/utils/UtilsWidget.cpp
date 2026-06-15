#include <assist/utils/UtilsWidget.h>
#include <assist/visual/widget/WidgetFactory.h>

namespace assist::utils {

int invsimyCLASS = assist::visual::WidgetFactory::RegisterWidget()
.add<ButtonWidget>()
// .add<PointSelectorWidget>()
// .add<AngleSelectorWidget>()
;

}

