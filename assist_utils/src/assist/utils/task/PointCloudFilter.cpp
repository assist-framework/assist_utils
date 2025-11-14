#include <assist/utils/task/PointCloudFilter.h>
#include <assist/core/ObjectFactory.h>


namespace assist::utils
{

int PointCloudFilterClass = core::RegisterObject()
.add_task<PointCloudFilter>("PointCloudFilter filters a point cloud by removing points closer than a "
                            "given distance from a center point. If 'bypass' is enabled, the input "
                            "cloud is forwarded unchanged.");

}
