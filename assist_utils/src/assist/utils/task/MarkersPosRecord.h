#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskPolicy.h>

namespace assist::utils {

class MarkersPosRecord : public core::TaskNode {
public:
    core::DataLinkIn<bool> d_confirmMarkerPos;
    core::DataLinkIn<std::vector<Vec3d>> d_currentMarkersPos;
    core::DataLinkOut<std::vector<Vec3d>> d_markersPosToTrack;

    // =====================================================
    // Task: Get Marker Positions to Track
    // =====================================================
    class Task_GetMarkerPosToTrack
        : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_GetMarkerPosToTrack(const core::BaseInitTask& init)
        : LocalTaskType(init) {
            m_owner = dynamic_cast<MarkersPosRecord*>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification*) override { execute(); }
        void on_validation(core::TaskEvent_TaskValidation*) override { execute(); }

    private:
        void execute() {
            const auto& currentPos = m_owner->d_currentMarkersPos.getValue();
            m_owner->m_markerSize = currentPos.size();

            if (m_owner->d_confirmMarkerPos.getValue() && m_owner->m_markerSize > 0) {
                auto& markerPostoTrack = m_owner->d_markersPosToTrack.beginEdit();
                markerPostoTrack.insert(markerPostoTrack.end(), currentPos.begin(), currentPos.end());
                m_owner->d_markersPosToTrack.endEdit();
            }
        }

        MarkersPosRecord* m_owner = nullptr;
    };

    // =====================================================
    // Task instance
    // =====================================================
    Task_GetMarkerPosToTrack m_task_getMarkerPosToTrack;

    // =====================================================
    // Constructor
    // =====================================================
    MarkersPosRecord()
    : d_confirmMarkerPos(initLink(&d_confirmMarkerPos, "confirmMarkerPos", "Confirm marker positions"))
    , d_currentMarkersPos(initLink(&d_currentMarkersPos, "currentMarkerPos", "Current markers positions"))
    , d_markersPosToTrack(initLink(&d_markersPosToTrack, "markersPosToTrack", "Positions to track"))
    , m_task_getMarkerPosToTrack(_init("getMarkerPosToTrack", "Copy confirmed marker positions to tracking vector"))
    {
        m_task_getMarkerPosToTrack.addRequirements(core::TaskRequirement_Connected::create({
            &d_confirmMarkerPos, &d_currentMarkersPos, &d_markersPosToTrack
        }));

        m_task_getMarkerPosToTrack.addInputModification({ &d_confirmMarkerPos });
    }

    // =====================================================
    // Description
    // =====================================================
    static const char* description() {
        return R"md(
Records marker positions when confirmation signal is received.

**Inputs**
- `confirmMarkerPos`: Boolean flag to confirm copying.
- `currentMarkerPos`: Current positions of all markers.

**Outputs**
- `markersPosToTrack`: Vector of marker positions to track.
)md";
    }

private:
    size_t m_markerSize = 0;
};

} // namespace assist::utils
