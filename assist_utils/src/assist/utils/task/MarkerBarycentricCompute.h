#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::utils {

class MarkerBarycentricCompute : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_marker;
    core::DataLinkIn<std::vector<Vec3d>> d_markerInhale;
    core::DataLinkIn<std::vector<Vec3d>> d_markerExhale;
    core::DataLinkOut<std::vector<double>> d_baryCoord;

    class Task_MarkerBarycentricCompute : public core::LocalTask<MarkerBarycentricCompute>,
                                          public core::TaskRequirement<core::TaskRequirement_Connected>,
                                          public core::TaskInput<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_MarkerBarycentricCompute(const core::BaseInitTask &init)
        : LocalTaskType(init)
        {}

        void on_modification(core::TaskEvent_Modification*) override {
            int size = m_owner->d_marker.getValue().size();
            auto& bary = m_owner->d_baryCoord.beginEdit();
            bary.clear();

            for(int i = 0; i < size; i++) {
                Vec3d a = m_owner->d_markerInhale.getValue()[i];
                Vec3d b = m_owner->d_markerExhale.getValue()[i];
                Vec3d c = m_owner->d_marker.getValue()[i];
                double alpha = (c - a).norm() / (b - a).norm();
                bary.push_back(alpha);
            }
            m_owner->d_baryCoord.endEdit();
        }

        void on_validation(core::TaskEvent_TaskValidation*) override {
            on_modification(nullptr);
        }
    };

    Task_MarkerBarycentricCompute m_task;

    MarkerBarycentricCompute()
        : d_marker(initLink(&d_marker, "markers", "Input markers"))
        , d_markerInhale(initLink(&d_markerInhale, "markerInhale", "Inhale marker positions"))
        , d_markerExhale(initLink(&d_markerExhale, "markerExhale", "Exhale marker positions"))
        , d_baryCoord(initLink(&d_baryCoord, "baryCoord", "Computed barycentric coordinates"))
        , m_task(_init("Compute", "Compute barycentric coordinates of markers"))
    {
        m_task.addRequirementsConnected({&d_marker, &d_markerInhale, &d_markerExhale, &d_baryCoord});
        m_task.addInputModification({&d_marker});
    }

    const char * getHelp() const override {
        return "Computes barycentric coordinates of markers relative to inhale and exhale marker sets.";
    }
};

}
