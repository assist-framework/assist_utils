#include <assist/inverse_simulation/UtilsWidget.h>
#include <assist/visual/widget/WidgetFactory.h>

namespace assist::utils {

int invsimyCLASS = assist::visual::WidgetFactory::RegisterClass()
.add_data_widget<Button,ButtonWidget>()
.add_data_widget<PointSelector,PointSelectorWidget>()
;

}

