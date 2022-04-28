#include <ros2/utils/qt/GraphDataWidget.h>
#include <ros2/flow/qt/GenericWidget.h>
#include <ros2/flow/qt/DataWidgetFactory.h>

namespace ros2::utils::qt {

int regWidgetsGraph = flow::qt::DataWidgetFactory::RegisterClass()
.add<Data<DataGraph> , QDataGraph >();

}
