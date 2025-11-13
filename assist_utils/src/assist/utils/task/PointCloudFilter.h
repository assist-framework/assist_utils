#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/Vec.h>


namespace assist::utils {

class PointCloudFilter : public core::SimpleTaskNode
                       , public core::TaskRequirement<core::TaskRequirement_Connected>
                       , public core::TaskInput<core::TaskInput_OnModification> {
public:

    core::DataLinkIn<std::vector<Vector3>> d_inputPointCloud;
    core::DataLinkOut<std::vector<Vector3>> d_filteredPointCloud;

    Params<bool> d_bypass;
    Params<Vec3d> d_centerPoint;
    Params<double> d_distance;

    PointCloudFilter()
    : d_inputPointCloud(_init("d_inputPointCloud",  "d_inputPointCloud"))
    , d_filteredPointCloud(_init("d_filteredPointCloud",  "d_filteredPointCloud"))
    , d_bypass(_init(false, "bypass", "bypass"))
    , d_centerPoint(_init(Vec3d(0,0,0), "centerPoint", "centerPoint"))
    , d_distance(_init(0.01,"distance","distance"))
    {
        addRequirementsConnected({&d_inputPointCloud,&d_filteredPointCloud});
        addInputModification({&d_inputPointCloud,&d_bypass,&d_centerPoint,&d_distance});
    }

    void on_modification(core::TaskEvent_Modification *) override {
        if (!d_bypass.getValue())
            d_filteredPointCloud.setValue(d_inputPointCloud.getValue());
        else {

            double d = d_distance.getValue();
            int size = d_inputPointCloud.getValue().size();

            for (int i=0; i<size; i++) {
                Vector3 diff = d_centerPoint.getValue() - d_inputPointCloud.getValue().at(i);
                if (abs(diff.x()) >= d || abs(diff.y()) >= d  || abs(diff.z()) >= d) {
                    d_filteredPointCloud.beginEdit().push_back(d_inputPointCloud.getValue().at(i));
                }
            }

        }
    }

    const char* getHelp() const override {
        return "PointCloudFilter filters a point cloud based on distance from a given center point. "
               "If 'bypass' is enabled, the input point cloud is copied directly to the output. "
               "Otherwise, only points outside the specified distance threshold are kept.";
    }
};

}
