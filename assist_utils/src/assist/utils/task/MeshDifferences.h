#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::utils {

class MeshDifferences : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_mesh1;
    core::DataLinkIn<std::vector<Vec3d>> d_mesh2;
    core::DataLinkIn<Vec3d> d_cible;
    core::DataLinkOut<double> d_averageDifferences;
    core::DataLinkOut<double> d_ErrorTipCible;
    core::DataLinkOut<unsigned> d_vecSize;

    // =====================================================
    // Task 1 : Compute average differences between two meshes
    // =====================================================
    class Task_Compute : public core::LocalTask<MeshDifferences>
                       , public core::TaskRequirement<core::TaskRequirement_Connected>
                       , public core::TaskInput<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_Compute(const core::BaseInitTask& init)
        : LocalTaskType(init) {}

        void on_modification(core::TaskEvent_Modification*) override { execute(); }
        void on_validation(core::TaskEvent_TaskValidation*) override { execute(); }

    private:
        void execute() {
            const auto& mesh1 = m_owner->d_mesh1.getValue();
            const auto& mesh2 = m_owner->d_mesh2.getValue();

            double diff = 0.0;
            const int size = static_cast<int>(mesh1.size());
            const int size2 = static_cast<int>(mesh2.size());

            if (size == size2 && size > 0) {
                for (int i = 0; i < size; ++i)
                    diff += (mesh1[i] - mesh2[i]).norm();

                m_owner->d_averageDifferences.setValue(diff / size);

                if (m_owner->d_vecSize.isConnected())
                    m_owner->d_vecSize.setValue(static_cast<unsigned>(size));
            }
        }
    };

    // =====================================================
    // Task 2 : Compute distance between first vertex and target point
    // =====================================================
    class Task_Compute2 : public core::LocalTask<MeshDifferences>
                        , public core::TaskRequirement<core::TaskRequirement_Connected>
                        , public core::TaskInput<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_Compute2(const core::BaseInitTask& init)
        : LocalTaskType(init) {}

        void on_modification(core::TaskEvent_Modification*) override { execute(); }
        void on_validation(core::TaskEvent_TaskValidation*) override { execute(); }

    private:
        void execute() {
            const auto& mesh1 = m_owner->d_mesh1.getValue();
            const auto& cible = m_owner->d_cible.getValue();

            if (!mesh1.empty()) {
                double diff = (mesh1[0] - cible).norm();
                m_owner->d_ErrorTipCible.setValue(diff);
            }
        }
    };

    // =====================================================
    // Task instances
    // =====================================================
    Task_Compute m_task_compute;
    Task_Compute2 m_task_compute2;

    // =====================================================
    // Constructor
    // =====================================================
    MeshDifferences()
    : d_mesh1(initLink(&d_mesh1, "mesh1", "Input mesh 1 (list of 3D points)"))
    , d_mesh2(initLink(&d_mesh2, "mesh2", "Input mesh 2 (list of 3D points)"))
    , d_cible(initLink(&d_cible, "cible", "Target point in 3D space"))
    , d_averageDifferences(initLink(&d_averageDifferences, "avg_diff", "Average positional difference between meshes"))
    , d_ErrorTipCible(initLink(&d_ErrorTipCible, "error_tip_target", "Distance between first vertex and target point"))
    , d_vecSize(initLink(&d_vecSize, "size", "Number of points in the meshes"))
    , m_task_compute(_init("Compute", "Compute average positional differences between two meshes"))
    , m_task_compute2(_init("Compute2", "Compute distance between first vertex of mesh and target point"))
    {
        m_task_compute.addRequirementsConnected({&d_mesh1, &d_mesh2, &d_averageDifferences});
        m_task_compute.addInputModification({&d_mesh1, &d_mesh2});

        m_task_compute2.addRequirementsConnected({&d_mesh1, &d_cible, &d_ErrorTipCible});
        m_task_compute2.addInputModification({ &d_mesh1, &d_cible });
    }

    // =====================================================
    // Description
    // =====================================================
    const char * getHelp() const override {
        return R"md(
Computes positional differences between two 3D meshes and the distance to a target point.

**Tasks**
- **Compute**: Calculates the average vertex-to-vertex distance between two meshes of equal size.
- **Compute2**: Calculates the distance between the first vertex of the first mesh and a target point.

**Inputs**
- `mesh1`, `mesh2`: Two 3D meshes represented as lists of points.
- `cible`: Target point in space.

**Outputs**
- `avg_diff`: Average positional difference.
- `error_tip_target`: Distance between the first vertex and target.
- `size`: Number of vertices in the mesh.
)md";
    }
};

} // namespace assist::utils
