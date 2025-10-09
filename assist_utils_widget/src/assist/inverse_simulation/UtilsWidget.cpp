#include <assist/inverse_simulation/UtilsWidget.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/core/components/RTScheduler.h>

namespace assist::utils {

int invsimyCLASS = assist::visual::WidgetFactory::RegisterClass()
.add_widget<ButtonWidget>()
.add_widget<PointSelectorWidget>()
.add_widget<AngleSelectorWidget>()
//.add_base_widget<core::RTScheduler , RTSchedulerWidget>()
;

}

