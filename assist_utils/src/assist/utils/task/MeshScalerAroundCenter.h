#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::utils {

class MeshScalerAroundCenter : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_sourceMesh;
    core::DataLinkIn<std::vector<Vec3d>> d_MeshToScale;
    core::DataLinkOut<std::vector<Vec3d>> d_MeshScaled;
    core::DataLinkIn<double> d_scale;

    MeshScalerAroundCenter()
        : d_sourceMesh(initLink(&d_sourceMesh, "mesh", "Mesh 1"))
        , d_MeshToScale(initLink(&d_MeshToScale, "meshToScale", "Mesh TO Scale"))
        , d_MeshScaled(initLink(&d_MeshScaled, "meshScaled", "mesh Scaled"))
        , d_scale(initLink(&d_scale, "scale", "scale"))
    {

        installTask("Scale", std::bind(&MeshScalerAroundCenter::scale,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_sourceMesh,&d_MeshToScale,&d_MeshScaled,&d_scale}))
                .addInputs(core::TaskInput_OnModification::create({&d_sourceMesh,&d_MeshToScale}))
                .addInputs(core::TaskInput_OnTaskValidation::create());


    }

    virtual void scale(core::TaskEvent* ) {
         std::vector<Vec3d> & meshScaled = d_MeshScaled.beginEdit();
         double scale = d_scale.getValue();
         std::vector<Vec3d> mesh = d_sourceMesh.getValue();
         std::vector<Vec3d>  meshToScale = d_MeshToScale.getValue();
         meshScaled.clear();

         Vec3d minBounds,maxBounds;
         CalculateBoundingBox(mesh,minBounds,maxBounds);
         Vec3d center( (minBounds[0]+maxBounds[0])/2,
                       (minBounds[1]+maxBounds[1])/2,
                       (minBounds[2]+maxBounds[2])/2);

         //X' = C + s * (X-C)
         for (unsigned i = 0; i < meshToScale.size(); i++){
             Vec3d ScalePoint = center + scale * (meshToScale[i] - center);
             meshScaled.push_back(ScalePoint);
         }
         d_MeshScaled.endEdit();
     }


    void CalculateBoundingBox(const std::vector<Vec3d>& vertices, Vec3d& minBounds, Vec3d& maxBounds) {
        // Initialize min and max bounds
        double max = std::numeric_limits<double>::max();
        double min = std::numeric_limits<double>::lowest();
        minBounds = Vec3d(max,max,max);
        maxBounds = Vec3d(min,min,min);

        // Iterate over all vertices to find the bounding box
        for (const auto& vertex : vertices) {
            if (vertex.x() < minBounds.x()) minBounds.x() = vertex.x();
            if (vertex.y() < minBounds.y()) minBounds.y() = vertex.y();
            if (vertex.z() < minBounds.z()) minBounds.z() = vertex.z();

            if (vertex.x() > maxBounds.x()) maxBounds.x() = vertex.x();
            if (vertex.y() > maxBounds.y()) maxBounds.y() = vertex.y();
            if (vertex.z() > maxBounds.z()) maxBounds.z() = vertex.z();
        }
    }






};

}
