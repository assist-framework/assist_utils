#include <ros2_utils/RangeDataWidget.h>
#include <ros2/flow/qt/SimpleDataWidget.h>
#include <ros2/flow/qt/GenericWidget.h>
#include <ros2/flow/qt/DataWidgetFactory.h>

namespace ros2::utils {

int regWidgets = flow::qt::DataWidgetFactory::RegisterClass()
.add<Data<Range1> , QTrackBarWidget<1> >()
.add<Data<Range2> , QTrackBarWidget<2> >()
.add<Data<Range3> , QTrackBarWidget<3> >()
;

}
