#include <ros2_utils/RangeDataWidget.h>
#include <sofa/helper/Factory.h>
#include <sofa/gui/qt/SimpleDataWidget.h>
#include <sofa/gui/qt/GenericWidget.h>

namespace ros2::utils {

sofa::helper::Creator<sofa::gui::qt::DataWidgetFactory, sofa::gui::qt::GenericDataWidget< sofa::Data<Range1 >, QTrackBarWidget<1> > >	DWClass_graphUCRange1("Range1",true);
sofa::helper::Creator<sofa::gui::qt::DataWidgetFactory, sofa::gui::qt::GenericDataWidget< sofa::Data<Range2 >, QTrackBarWidget<2> > >	DWClass_graphUCRange2("Range2",true);
sofa::helper::Creator<sofa::gui::qt::DataWidgetFactory, sofa::gui::qt::GenericDataWidget< sofa::Data<Range3 >, QTrackBarWidget<3> > >	DWClass_graphUCRange3("Range3",true);

}
