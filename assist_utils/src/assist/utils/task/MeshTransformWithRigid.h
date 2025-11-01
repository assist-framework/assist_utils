#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskPolicy.h>

namespace assist::utils {

class MeshTransformWithRigid : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>>  d_mesh1;
    core::DataLinkIn<Rigid3d>             d_rigid;
    core::DataLinkOut<std::vector<Vec3d>> d_mesh2;

    // =====================================================
    // Task: Apply rigid transform to mesh
    // =====================================================
    class Task_Transform
        : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_Transform(const core::BaseInitTask& init)
            : LocalTaskType(init) {
            m_owner = dynamic_cast<MeshTransformWithRigid*>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification*) override { execute(); }
        void on_validation(core::TaskEvent_TaskValidation*) override { execute(); }

    private:
        void execute() {
            auto& outMesh = m_owner->d_mesh2.beginEdit();
            outMesh.clear();

            const auto& meshIn = m_owner->d_mesh1.getValue();
            const auto& rigid = m_owner->d_rigid.getValue();

            Mat4x4 mat = rigid.transform();
            Mat3x3d rotation;
            Vec3d translation;
            for (unsigned j = 0; j < 3; ++j) {
                translation[j] = mat[j][3];
                for (unsigned i = 0; i < 3; ++i)
                    rotation[j][i] = mat[j][i];
            }

            for (const auto& v : meshIn) {
                outMesh.push_back(rotation * v + translation);
            }

            m_owner->d_mesh2.endEdit();
        }

        MeshTransformWithRigid* m_owner = nullptr;
    };

    // =====================================================
    // Task instance
    // =====================================================
    Task_Transform m_task_transform;

    // =====================================================
    // Constructor
    // =====================================================
    MeshTransformWithRigid()
        : d_mesh1(initLink(&d_mesh1, "meshIn", "Input mesh to be transformed"))
        , d_rigid(initLink(&d_rigid, "rigid", "Rigid transformation"))
        , d_mesh2(initLink(&d_mesh2, "meshOut", "Transformed output mesh"))
        , m_task_transform(_init("Transform", "Apply rigid transformation to input mesh"))
    {
        m_task_transform.addRequirements(core::TaskRequirement_Connected::create({
            &d_mesh1, &d_rigid, &d_mesh2
        }));
        m_task_transform.addInputModification({ &d_mesh1, &d_rigid });
    }

    // =====================================================
    // Description
    // =====================================================
    static const char* description() {
        return R"md(
Applies a rigid transformation to an input mesh.

**Inputs**
- `meshIn`: Mesh vertices to transform.
- `rigid`: Rigid transformation (rotation + translation).

**Outputs**
- `meshOut`: Transformed mesh vertices.
)md";
    }
};

} // namespace assist::utils
