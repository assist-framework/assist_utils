#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <limits>

namespace assist::utils {

class MeshScalerAroundCenter : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_sourceMesh;
    core::DataLinkIn<std::vector<Vec3d>> d_MeshToScale;
    core::DataLinkOut<std::vector<Vec3d>> d_MeshScaled;
    core::DataLinkIn<double> d_scale;

    class Task_ScaleMesh
            : public core::LocalTask<MeshScalerAroundCenter>
            , public core::TaskRequirement<core::TaskRequirement_Connected>
            , public core::TaskInput<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_ScaleMesh(const core::BaseInitTask& init)
            : LocalTaskType(init)
        {}

        void on_modification(core::TaskEvent_Modification*) override {
            scaleMesh();
        }

        void on_validation(core::TaskEvent_TaskValidation*) override {
            scaleMesh();
        }

    private:
        void scaleMesh() {
            auto& owner = *m_owner;
            std::vector<Vec3d>& meshScaled = owner.d_MeshScaled.beginEdit();
            const std::vector<Vec3d>& mesh = owner.d_sourceMesh.getValue();
            const std::vector<Vec3d>& meshToScale = owner.d_MeshToScale.getValue();
            double scale = owner.d_scale.getValue();
            meshScaled.clear();

            Vec3d minBounds, maxBounds;
            owner.CalculateBoundingBox(mesh, minBounds, maxBounds);
            Vec3d center = (minBounds + maxBounds) * 0.5;

            for (const auto& vertex : meshToScale) {
                meshScaled.push_back(center + scale * (vertex - center));
            }

            owner.d_MeshScaled.endEdit();
        }
    };

    Task_ScaleMesh m_task;

    MeshScalerAroundCenter()
        : d_sourceMesh(initLink(&d_sourceMesh, "mesh", "Source mesh points"))
        , d_MeshToScale(initLink(&d_MeshToScale, "meshToScale", "Mesh points to scale"))
        , d_MeshScaled(initLink(&d_MeshScaled, "meshScaled", "Output scaled mesh points"))
        , d_scale(initLink(&d_scale, "scale", "Scaling factor"))
        , m_task(_init("Scale", "Scale mesh around its bounding box center"))
    {
        m_task.addRequirementsConnected({&d_sourceMesh, &d_MeshToScale, &d_MeshScaled, &d_scale});
        m_task.addInputModification({&d_sourceMesh, &d_MeshToScale});
    }

    const char * getHelp() const override {
        return "Scales a mesh around the center of a source mesh's bounding box.";
    }

private:
    void CalculateBoundingBox(const std::vector<Vec3d>& vertices, Vec3d& minBounds, Vec3d& maxBounds) {
        double maxVal = std::numeric_limits<double>::max();
        double minVal = std::numeric_limits<double>::lowest();
        minBounds = Vec3d(maxVal, maxVal, maxVal);
        maxBounds = Vec3d(minVal, minVal, minVal);

        for (const auto& vertex : vertices) {
            if(vertex.x() < minBounds.x()) minBounds.x() = vertex.x();
            if(vertex.y() < minBounds.y()) minBounds.y() = vertex.y();
            if(vertex.z() < minBounds.z()) minBounds.z() = vertex.z();

            if(vertex.x() > maxBounds.x()) maxBounds.x() = vertex.x();
            if(vertex.y() > maxBounds.y()) maxBounds.y() = vertex.y();
            if(vertex.z() > maxBounds.z()) maxBounds.z() = vertex.z();
        }
    }
};

}
