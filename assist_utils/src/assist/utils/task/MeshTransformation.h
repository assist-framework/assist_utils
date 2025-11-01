#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskPolicy.h>
#include <Eigen/Dense>

namespace assist::utils {

class MeshTransformation : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_mesh1;
    core::DataLinkIn<Mat4x4d> d_transformationMatrix;
    core::DataLinkOut<std::vector<Vec3d>> d_mesh2;

    // =====================================================
    // Task: Apply transformation matrix to mesh
    // =====================================================
    class Task_Compute
        : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_Compute(const core::BaseInitTask& init)
            : LocalTaskType(init) {
            m_owner = dynamic_cast<MeshTransformation*>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification*) override { execute(); }
        void on_validation(core::TaskEvent_TaskValidation*) override { execute(); }

    private:
        void execute() {
            const auto& source_mesh = m_owner->d_mesh1.getValue();
            Mat4x4d transformMat = m_owner->d_transformationMatrix.getValue();

            std::vector<Eigen::Vector3d> eigenSource, eigenTarget;
            for (const auto& v : source_mesh) {
                eigenSource.push_back(Eigen::Vector3d(v[0], v[1], v[2]));
            }

            // Apply transformation
            Eigen::Affine3d transformation = m_owner->vectorToAffine3d(transformMat);
            eigenTarget.clear();
            for (const auto& node : eigenSource) {
                eigenTarget.push_back(transformation * node);
            }

            // Convert back to Vec3d
            auto& target_mesh = m_owner->d_mesh2.beginEdit();
            target_mesh.clear();
            for (const auto& v : eigenTarget) {
                target_mesh.push_back(Vec3d(v[0], v[1], v[2]));
            }
            m_owner->d_mesh2.endEdit();
        }

        MeshTransformation* m_owner = nullptr;
    };

    Task_Compute m_task_compute;

    // =====================================================
    // Constructor
    // =====================================================
    MeshTransformation()
        : d_mesh1(initLink(&d_mesh1, "mesh1", "Input mesh to transform"))
        , d_transformationMatrix(initLink(&d_transformationMatrix, "transformationMatrix", "4x4 transformation matrix"))
        , d_mesh2(initLink(&d_mesh2, "mesh2", "Transformed mesh output"))
        , m_task_compute(_init("Compute", "Apply a 4x4 transformation matrix to the input mesh"))
    {
        m_task_compute.addRequirements(core::TaskRequirement_Connected::create({
            &d_mesh1, &d_mesh2, &d_transformationMatrix
        }));
        m_task_compute.addInputModification({ &d_mesh1, &d_transformationMatrix });
    }

    // =====================================================
    // Helper
    // =====================================================
    Eigen::Affine3d vectorToAffine3d(const Mat4x4d& matrix) {
        Eigen::Matrix4d mat;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                mat(i, j) = matrix[i][j];
        return Eigen::Affine3d(mat);
    }

    // =====================================================
    // Description
    // =====================================================
    static const char* description() {
        return R"md(
Applies a 4x4 transformation matrix to each vertex of the input mesh.

**Inputs**
- `mesh1`: Original mesh to transform.
- `transformationMatrix`: 4x4 transformation matrix.

**Outputs**
- `mesh2`: Transformed mesh.
)md";
    }
};

} // namespace assist::utils
