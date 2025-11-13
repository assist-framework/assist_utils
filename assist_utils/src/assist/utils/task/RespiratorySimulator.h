#pragma once

#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <cmath>
#include <vector>

namespace assist::utils {

class RespiratorySimulator : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_markers;
    core::DataLinkOut<std::vector<Vec3d>> d_markersOut;
    core::DataLinkIn<double> d_amplitude;
    core::DataLinkIn<double> d_dx;
    core::DataLinkIn<bool> d_start;

    // Internal task class
    class Task_RespiratorySimulator
        : public core::LocalTask<RespiratorySimulator>
        , public core::TaskRequirement<core::TaskRequirement_Connected>
        , public core::TaskInput<core::TaskInput_OnAnySignal, core::TaskInput_OnTaskValidation>
    {
    public:
        Task_RespiratorySimulator(const core::BaseInitTask & init)
            : LocalTaskType(init)
        {}

        void on_any_signal() override {
            if (!m_owner->d_start.getValue()) return;

            std::vector<Vec3d> & markersOut = m_owner->d_markersOut.beginEdit();
            const std::vector<Vec3d> & markersIn = m_owner->d_markers.getValue();

            markersOut.resize(markersIn.size());
            m_owner->displacementDist += m_owner->dx * m_owner->direction;

            for (std::size_t i = 0; i < markersIn.size(); i++) {
                markersOut[i][0] = markersIn[i][0];
                markersOut[i][1] = markersIn[i][1] + m_owner->displacementDist;
                markersOut[i][2] = markersIn[i][2];
            }

            if (std::abs(m_owner->displacementDist) >= m_owner->d_amplitude.getValue()) {
                m_owner->direction *= -1;
            }

            m_owner->d_markersOut.endEdit();
        }

        void on_validation(core::TaskEvent_TaskValidation * ev) override {
            on_any_signal();
        }
    };

    Task_RespiratorySimulator m_task;

    RespiratorySimulator()
    : d_markers(initLink(&d_markers, "markers", "Input marker positions"))
    , d_markersOut(initLink(&d_markersOut, "markersOut", "Output marker positions after displacement"))
    , d_amplitude(initLink(&d_amplitude, "amplitude", "Maximum displacement amplitude"))
    , d_dx(initLink(&d_dx, "d_dx", "Incremental displacement per tick"))
    , d_start(initLink(&d_start, "start", "Enable or disable simulation"))
    , m_task(_init("Compute", "Simulate respiratory motion on marker positions"))
    {
        m_task.addRequirementsConnected({&d_markers, &d_markersOut, &d_amplitude, &d_dx, &d_start});

        // Triggered by any signal, formerly d_scheduler
    }

    virtual void init() override {
        direction = 1;
        displacementDist = 0;
        dx = d_dx.isConnected() ? d_dx.getValue() : 0.0;
    }

    const char * getHelp() const override {
        return "RespiratorySimulator task node: simulates respiratory motion on input markers based on amplitude and dx, triggered by scheduler signals.";
    }

private:
    int direction;
    double displacementDist;
    double dx;
};

}
