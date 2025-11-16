#pragma once

#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <cmath>
#include <vector>

namespace assist::utils {

class RespiratorySimulator
    : public core::SimpleTaskNode
    , public core::TaskRequirement<core::TaskRequirement_Connected>
    , public core::TaskInput<core::TaskInput_OnSignal<core::RTEvent>, core::TaskInput_OnTaskValidation>
{
public:
    core::DataLinkIn<std::vector<Vec3d>> d_markers;
    core::DataLinkOut<std::vector<Vec3d>> d_markersOut;
    core::DataLinkIn<double> d_amplitude;
    core::DataLinkIn<double> d_dx;
    core::DataLinkIn<bool> d_start;

    RespiratorySimulator()
        : core::TaskInput_OnSignal<core::RTEvent>("rt_event")
        , d_markers(initLink(&d_markers, "markers", "Input marker positions"))
        , d_markersOut(initLink(&d_markersOut, "markersOut", "Output marker positions after displacement"))
        , d_amplitude(initLink(&d_amplitude, "amplitude", "Maximum displacement amplitude"))
        , d_dx(initLink(&d_dx, "d_dx", "Incremental displacement per tick"))
        , d_start(initLink(&d_start, "start", "Enable or disable simulation"))
    {
        addRequirementsConnected({&d_markers, &d_markersOut, &d_amplitude, &d_dx, &d_start});
        core::TaskInput_OnSignal<core::RTEvent>::setSignalName("scheduler");
    }

    //-----------------------------------------------------------------
    // Initialisation
    //-----------------------------------------------------------------
    void init() override {
        direction = 1;
        displacementDist = 0.0;
        dx = d_dx.isConnected() ? d_dx.getValue() : 0.0;
    }

protected:

    //-----------------------------------------------------------------
    // Exécuté à chaque signal (équivalent de on_any_signal)
    //-----------------------------------------------------------------
    void on_signal(core::RTEvent *) override {
        if (!d_start.getValue())
            return;

        auto & markersOut = d_markersOut.beginEdit();
        const auto & markersIn = d_markers.getValue();

        markersOut.resize(markersIn.size());

        displacementDist += dx * direction;

        for (std::size_t i = 0; i < markersIn.size(); i++) {
            markersOut[i][0] = markersIn[i][0];
            markersOut[i][1] = markersIn[i][1] + displacementDist;
            markersOut[i][2] = markersIn[i][2];
        }

        if (std::abs(displacementDist) >= d_amplitude.getValue()) {
            direction *= -1;
        }

        d_markersOut.endEdit();
    }

    //-----------------------------------------------------------------
    // Validation = même comportement (ancien on_validation)
    //-----------------------------------------------------------------
    void on_validation(core::TaskEvent_TaskValidation *) override {
        on_signal(NULL);
    }

private:
    int direction = 1;
    double displacementDist = 0.0;
    double dx = 0.0;
};

} // namespace assist::utils
