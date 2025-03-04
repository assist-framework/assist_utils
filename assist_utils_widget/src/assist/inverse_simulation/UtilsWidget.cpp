#include <assist/inverse_simulation/UtilsWidget.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/core/components/RTScheduler.h>

namespace assist::utils {

int invsimyCLASS = assist::visual::WidgetFactory::RegisterClass()
.add_widget<Button,ButtonWidget>()
.add_widget<PointSelector,PointSelectorWidget>()
.add_widget<AngleSelector,AngleSelectorWidget>()
//.add_base_widget<core::RTScheduler , RTSchedulerWidget>()
;

}

