#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>
#include <Eigen/Dense>

namespace assist::utils {

class CentroidCalculation : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_mesh;
    core::DataLinkOut<Rigid3d> d_centroid;

    CentroidCalculation()
        : d_mesh(initLink(&d_mesh, "mesh", "Mesh 1"))
        , d_centroid(initLink(&d_centroid, "centroid", "Centroid"))

    {
        installTask("computeCentroid", std::bind(&CentroidCalculation::computeCentroid, this, std::placeholders::_1))
            .addRequirements(core::TaskRequirement_Connected::create({&d_mesh, &d_centroid}))
            .addInputs(core::TaskInput_OnModification::create({&d_mesh}))
            .addInputs(core::TaskInput_OnTaskValidation::create());
    }

    // Function to compute the centroids of the point clouds
    void computeCentroid(core::TaskEvent*) {
        Vec3d centroidP(0, 0, 0);
        Rigid3d & m_centroid = d_centroid.beginEdit();
        std::vector<Vec3d> points = d_mesh.getValue();

        for (unsigned i = 0; i < points.size(); i++)
            centroidP += points[i];

        centroidP /= d_mesh.getValue().size();

        m_centroid.getCenter() = centroidP;
        m_centroid.getOrientation() = Quat(0,0,0,1);

        d_centroid.endEdit();
    }
};

}
