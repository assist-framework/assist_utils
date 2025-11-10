#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::utils {

class MarkerCompute : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_markerInhale;
    core::DataLinkIn<std::vector<Vec3d>> d_markerExhale;
    core::DataLinkIn<std::vector<double>> d_baryCoordIn;
    core::DataLinkOut<std::vector<Vec3d>> d_markerDirect;

    // =====================================================
    // Task: Compute markers by barycentric interpolation
    // =====================================================
    class Task_CalculatePoint : public core::LocalTask<MarkerCompute>
                              , public core::TaskRequirement<core::TaskRequirement_Connected>
                              , public core::TaskInput<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_CalculatePoint(const core::BaseInitTask& init)
        : LocalTaskType(init) {}

        void on_modification(core::TaskEvent_Modification*) override { execute(); }
        void on_validation(core::TaskEvent_TaskValidation*) override { execute(); }

    private:
        void execute() {
            const auto& inhale = m_owner->d_markerInhale.getValue();
            const auto& exhale = m_owner->d_markerExhale.getValue();
            const auto& bary = m_owner->d_baryCoordIn.getValue();

            auto& markers = m_owner->d_markerDirect.beginEdit();
            markers.clear();

            int size = bary.size();
            for (int i = 0; i < size; ++i) {
                Vec3d p = inhale[i] * bary[i] + exhale[i] * (1.0 - bary[i]);
                markers.push_back(p);
            }

            m_owner->d_markerDirect.endEdit();
        }
    };

    Task_CalculatePoint m_task_calculatePoint;

    // =====================================================
    // Constructor
    // =====================================================
    MarkerCompute()
    : d_markerInhale(initLink(&d_markerInhale, "markerInhale", "Marker positions at inhale"))
    , d_markerExhale(initLink(&d_markerExhale, "markerExhale", "Marker positions at exhale"))
    , d_baryCoordIn(initLink(&d_baryCoordIn, "baryCoordIn", "Barycentric coefficients"))
    , d_markerDirect(initLink(&d_markerDirect, "markerDirect", "Interpolated marker positions"))
    , m_task_calculatePoint(_init("CalculatePoint", "Compute interpolated marker positions using barycentric coordinates"))
    {
        m_task_calculatePoint.addRequirementsConnected({&d_markerDirect, &d_markerInhale, &d_markerExhale, &d_baryCoordIn});
        m_task_calculatePoint.addInputModification({ &d_baryCoordIn });
    }

    // =====================================================
    // Description
    // =====================================================
    const char * getHelp() const override {
        return R"md(
Computes interpolated marker positions between inhale and exhale positions using barycentric coefficients.

**Inputs**
- `markerInhale`: Marker positions at inhale.
- `markerExhale`: Marker positions at exhale.
- `baryCoordIn`: Barycentric coefficients (0..1).

**Outputs**
- `markerDirect`: Interpolated marker positions.
)md";
    }
};

} // namespace assist::utils
