#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskPolicy.h>
#include <Eigen/Dense>

namespace assist::utils {

class CentroidCalculation : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_mesh;
    core::DataLinkOut<Rigid3d> d_centroid;

    class Task_CentroidCalculation : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_CentroidCalculation(const core::BaseInitTask &init)
            : LocalTaskType(init)
        {
            m_owner = dynamic_cast<CentroidCalculation*>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification*) override {
            Vec3d centroidP(0, 0, 0);
            Rigid3d &m_centroid = m_owner->d_centroid.beginEdit();
            const std::vector<Vec3d>& points = m_owner->d_mesh.getValue();

            if(!points.empty()) {
                for(const auto& p : points)
                    centroidP += p;
                centroidP /= points.size();
            }

            m_centroid.getCenter() = centroidP;
            m_centroid.getOrientation() = Quat(0,0,0,1);
            m_owner->d_centroid.endEdit();
        }

        void on_validation(core::TaskEvent_TaskValidation*) override {
            on_modification(nullptr);
        }

    private:
        CentroidCalculation* m_owner;
    };

    Task_CentroidCalculation m_task;

    CentroidCalculation()
        : d_mesh(initLink(&d_mesh, "mesh", "Input mesh points"))
        , d_centroid(initLink(&d_centroid, "centroid", "Computed centroid as rigid transform"))
        , m_task(_init("computeCentroid", "Compute centroid of a set of 3D points"))
    {
        m_task.addRequirements(core::TaskRequirement_Connected::create({&d_mesh, &d_centroid}));
        m_task.addInputModification({&d_mesh});
    }

    static const char* description() {
        return "Computes the centroid of a set of 3D points and returns it as a rigid transform.";
    }
};

}
