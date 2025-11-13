#include <assist/utils/task/PointCloudFilter.h>
#include <assist/core/ObjectFactory.h>


namespace assist::utils
{

int PointCloudFilterClass = core::RegisterObject("PointCloudFilter")
.add_task<PointCloudFilter>();

}
