#include <ros2_utils/RangeDataWidget.h>
#include <ros2/flow/qt/Factory.h>
#include <ros2/flow/qt/SimpleDataWidget.h>
#include <ros2/flow/qt/GenericWidget.h>

namespace ros2::utils {

flow::qt::Creator<flow::qt::DataWidgetFactory, flow::qt::GenericDataWidget< Data<Range1 >, QTrackBarWidget<1> > >	DWClass_graphUCRange1("Range1",true);
flow::qt::Creator<flow::qt::DataWidgetFactory, flow::qt::GenericDataWidget< Data<Range2 >, QTrackBarWidget<2> > >	DWClass_graphUCRange2("Range2",true);
flow::qt::Creator<flow::qt::DataWidgetFactory, flow::qt::GenericDataWidget< Data<Range3 >, QTrackBarWidget<3> > >	DWClass_graphUCRange3("Range3",true);

}
