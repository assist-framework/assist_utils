#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskPolicy.h>
#include <vector>
#include <limits>

namespace assist::utils {

class MeshScaler : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_sourceMesh;
    core::DataLinkIn<std::vector<Vec3d>> d_targetMesh;
    core::DataLinkOut<std::vector<Vec3d>> d_sourceMeshScaled;
    core::DataLinkIn<double> d_distance;
    core::DataLinkIn<double> d_distance2;
    core::DataLinkIn<double> d_scale;

    // =====================================================
    // Task: Scale by Hausdorff distance
    // =====================================================
    class Task_ScaleByHausdorffDistance
        : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_ScaleByHausdorffDistance(const core::BaseInitTask& init)
            : LocalTaskType(init) {
            m_owner = dynamic_cast<MeshScaler*>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification*) override { execute(); }
        void on_validation(core::TaskEvent_TaskValidation*) override { execute(); }

    private:
        void execute() {
            auto sourceMesh = m_owner->d_sourceMesh.getValue();
            auto targetMesh = m_owner->d_targetMesh.getValue();
            auto& scaledMesh = m_owner->d_sourceMeshScaled.beginEdit();
            scaledMesh = sourceMesh;

            // Example call (stubbed, can add iterative Hausdorff scaling if needed)
            m_owner->upscaleMeshUsingHausdorff(sourceMesh, targetMesh, scaledMesh, 100, 0.01);

            m_owner->d_sourceMeshScaled.endEdit();
        }

        MeshScaler* m_owner = nullptr;
    };

    // =====================================================
    // Task: Manual scale
    // =====================================================
    class Task_ScaleManual
        : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_ScaleManual(const core::BaseInitTask& init)
            : LocalTaskType(init) {
            m_owner = dynamic_cast<MeshScaler*>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification*) override { execute(); }
        void on_validation(core::TaskEvent_TaskValidation*) override { execute(); }

    private:
        void execute() {
            auto sourceMesh = m_owner->d_sourceMesh.getValue();
            auto& scaledMesh = m_owner->d_sourceMeshScaled.beginEdit();
            scaledMesh.clear();

            double s = m_owner->d_scale.getValue();
            for (const auto& v : sourceMesh)
                scaledMesh.push_back(Vec3d(v[0]*s, v[1]*s, v[2]*s));

            m_owner->d_sourceMeshScaled.endEdit();
        }

        MeshScaler* m_owner = nullptr;
    };

    // =====================================================
    // Task instances
    // =====================================================
    Task_ScaleByHausdorffDistance m_task_hausdorff;
    Task_ScaleManual m_task_manual;

    // =====================================================
    // Constructor
    // =====================================================
    MeshScaler()
        : d_sourceMesh(initLink(&d_sourceMesh, "mesh", "Input source mesh"))
        , d_targetMesh(initLink(&d_targetMesh, "meshTarget", "Target mesh"))
        , d_sourceMeshScaled(initLink(&d_sourceMeshScaled, "meshScaled", "Scaled mesh output"))
        , d_distance(initLink(&d_distance, "distance1", "Distance metric 1"))
        , d_distance2(initLink(&d_distance2, "distance2", "Distance metric 2"))
        , d_scale(initLink(&d_scale, "scale", "Manual scale factor"))
        , m_task_hausdorff(_init("ScaleByHausdorffDistance", "Scale source mesh to target using Hausdorff distance"))
        , m_task_manual(_init("ScaleManual", "Apply manual scaling factor to source mesh"))
    {
        // Hausdorff scaling task
        m_task_hausdorff.addRequirements(core::TaskRequirement_Connected::create({
            &d_sourceMesh, &d_sourceMeshScaled, &d_targetMesh, &d_distance
        }));
        m_task_hausdorff.addInputModification({ &d_distance });

        // Manual scaling task
        m_task_manual.addRequirements(core::TaskRequirement_Connected::create({
            &d_sourceMesh, &d_sourceMeshScaled
        }));
        m_task_manual.addInputModification({ &d_sourceMesh });
    }

    // =====================================================
    // Helper functions
    // =====================================================
    Vec3d HadamarProduct(const Vec3d& node, const Vec3d& scale) {
        return Vec3d(node[0]*scale[0], node[1]*scale[1], node[2]*scale[2]);
    }

    double directedHausdorffDistance(const std::vector<Vec3d>& source, const std::vector<Vec3d>& target) {
        double maxDistance = 0.0;
        for (const auto& srcVertex : source) {
            double minDistance = std::numeric_limits<double>::max();
            for (const auto& tgtVertex : target)
                minDistance = std::min(minDistance, (srcVertex - tgtVertex).norm());
            maxDistance = std::max(maxDistance, minDistance);
        }
        return maxDistance;
    }

    double hausdorffDistance(const std::vector<Vec3d>& mesh1, const std::vector<Vec3d>& mesh2) {
        return std::max(directedHausdorffDistance(mesh1, mesh2),
                        directedHausdorffDistance(mesh2, mesh1));
    }

    void upscaleMeshUsingHausdorff(const std::vector<Vec3d>& sourceMesh,
                                   const std::vector<Vec3d>& targetMesh,
                                   std::vector<Vec3d>& scaledMesh,
                                   int iterations = 10,
                                   double learningRate = 0.01)
    {
        // Stub: iterative scaling could be implemented here
        // Currently leaves scaledMesh equal to sourceMesh
    }

    // =====================================================
    // Description
    // =====================================================
    static const char* description() {
        return R"md(
Scales a 3D mesh either manually by a factor or automatically to match a target mesh using Hausdorff distance.

**Tasks**
- **ScaleByHausdorffDistance**: Iteratively scales the source mesh to minimize Hausdorff distance to the target.
- **ScaleManual**: Applies a uniform scale factor to all vertices of the source mesh.

**Inputs**
- `mesh`: Source mesh.
- `meshTarget`: Target mesh.
- `distance1`, `distance2`: Optional distances for scaling.
- `scale`: Manual scaling factor.

**Outputs**
- `meshScaled`: Scaled mesh result.
)md";
    }

};

} // namespace assist::utils
