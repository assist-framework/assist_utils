#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::utils {

class MarkerBarycentricCompute : public core::SimpleTaskNode,
                                 public core::TaskRequirement<core::TaskRequirement_Connected>,
                                 public core::TaskInput<core::TaskInput_OnModification,core::TaskInput_OnTaskValidation> {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_marker;
    core::DataLinkIn<std::vector<Vec3d>> d_markerInhale;
    core::DataLinkIn<std::vector<Vec3d>> d_markerExhale;
    core::DataLinkOut<std::vector<double>> d_baryCoord;

    MarkerBarycentricCompute()
        : d_marker(initLink(&d_marker, "markers", "Input markers"))
        , d_markerInhale(initLink(&d_markerInhale, "markerInhale", "Inhale marker positions"))
        , d_markerExhale(initLink(&d_markerExhale, "markerExhale", "Exhale marker positions"))
        , d_baryCoord(initLink(&d_baryCoord, "baryCoord", "Computed barycentric coordinates"))
    {
        addRequirementsConnected({&d_marker, &d_markerInhale, &d_markerExhale, &d_baryCoord});
        addInputModification({&d_marker});
    }

protected:

    //------------------------------------------------------------------
    // Called when the input is modified
    //------------------------------------------------------------------
    void on_modification(core::TaskEvent_Modification*) override
    {
        const auto& markers      = d_marker.getValue();
        const auto& inhale       = d_markerInhale.getValue();
        const auto& exhale       = d_markerExhale.getValue();

        int size = markers.size();
        auto& bary = d_baryCoord.beginEdit();
        bary.clear();

        for(int i = 0; i < size; i++)
        {
            const Vec3d& a = inhale[i];
            const Vec3d& b = exhale[i];
            const Vec3d& c = markers[i];

            double alpha = (c - a).norm() / (b - a).norm();
            bary.push_back(alpha);
        }

        d_baryCoord.endEdit();
    }

    //------------------------------------------------------------------
    // Called at validation → reuse computation
    //------------------------------------------------------------------
    void on_validation(core::TaskEvent_TaskValidation*) override
    {
        on_modification(nullptr);
    }
};

} // namespace assist::utils
