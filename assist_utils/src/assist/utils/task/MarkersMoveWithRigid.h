#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RigidTypes.h>

namespace assist::utils {

class MarkersMoveWithRigid : public core::TaskNode {
private:
    bool m_init = false;
    std::vector<Vec3d> relPos;

public:
    core::DataLinkIn<std::vector<Vec3d>> d_markersIn;
    core::DataLinkIn<bool> d_init;
    core::DataLinkIn<Rigid3d> d_RobotEEF;
    core::DataLinkIn<Rigid3d> d_RobotEEFInit;
    core::DataLinkOut<std::vector<Vec3d>> d_markersOut;

    // =====================================================
    // Task: Initialize relative positions
    // =====================================================
    class Task_Initialize
        : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_Initialize(const core::BaseInitTask& init)
            : LocalTaskType(init) {
            m_owner = dynamic_cast<MarkersMoveWithRigid*>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification*) override { execute(); }
        void on_validation(core::TaskEvent_TaskValidation*) override { execute(); }

    private:
        void execute() {
            if (!m_owner->m_init && m_owner->d_init.getValue()) {
                Quat initialRotationInverse = m_owner->d_RobotEEFInit.getValue().getOrientation().inverse();
                Vec3d initialTranslation = m_owner->d_RobotEEFInit.getValue().getCenter();
                Mat3x3d M;
                initialRotationInverse.toMatrix(M);

                m_owner->relPos.clear();
                const auto& markers = m_owner->d_markersIn.getValue();
                for (const auto& worldVec : markers) {
                    Vec3d localVec = M * (worldVec - initialTranslation);
                    m_owner->relPos.push_back(localVec);
                }
                m_owner->m_init = true;
            }
        }

        MarkersMoveWithRigid* m_owner = nullptr;
    };

    // =====================================================
    // Task: Move markers with current rigid pose
    // =====================================================
    class Task_MoveMarkers
        : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_MoveMarkers(const core::BaseInitTask& init)
            : LocalTaskType(init) {
            m_owner = dynamic_cast<MarkersMoveWithRigid*>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification*) override { execute(); }
        void on_validation(core::TaskEvent_TaskValidation*) override { execute(); }

    private:
        void execute() {
            if (m_owner->m_init) {
                Quat rotation = m_owner->d_RobotEEF.getValue().getOrientation();
                Vec3d translation = m_owner->d_RobotEEF.getValue().getCenter();
                Mat3x3d M;
                rotation.toMatrix(M);

                auto& newPos = m_owner->d_markersOut.beginEdit();
                newPos.clear();
                for (const auto& localVec : m_owner->relPos) {
                    newPos.push_back(M * localVec + translation);
                }
                m_owner->d_markersOut.endEdit();
            }
        }

        MarkersMoveWithRigid* m_owner = nullptr;
    };

    // =====================================================
    // Task instances
    // =====================================================
    Task_Initialize m_task_initialize;
    Task_MoveMarkers m_task_move;

    // =====================================================
    // Constructor
    // =====================================================
    MarkersMoveWithRigid()
        : d_markersIn(initLink(&d_markersIn, "d_markersIn", "Input markers positions"))
        , d_init(initLink(&d_init, "d_init", "Initialization flag"))
        , d_RobotEEF(initLink(&d_RobotEEF, "d_RobotEEF", "Current rigid pose"))
        , d_RobotEEFInit(initLink(&d_RobotEEFInit, "d_RobotEEFInit", "Initial rigid pose"))
        , d_markersOut(initLink(&d_markersOut, "d_markersOut", "Transformed marker positions"))
        , m_task_initialize(_init("Initialize", "Compute relative positions for markers"))
        , m_task_move(_init("MoveMarkers", "Update marker positions with current rigid pose"))
    {
        m_task_initialize.addRequirements(core::TaskRequirement_Connected::create({
            &d_markersIn, &d_RobotEEFInit, &d_init
        }));
        m_task_initialize.addInputModification({ &d_init });

        m_task_move.addRequirements(core::TaskRequirement_Connected::create({
            &d_markersIn, &d_RobotEEF, &d_markersOut
        }));
        m_task_move.addInputModification({ &d_RobotEEF });
    }

    // =====================================================
    // Description
    // =====================================================
    static const char* description() {
        return R"md(
Computes relative positions of markers based on initial rigid pose,
then updates marker positions according to the current rigid pose of the robot's end-effector.

**Inputs**
- `d_markersIn`: Original marker positions
- `d_init`: Flag to initialize relative positions
- `d_RobotEEF`: Current rigid end-effector pose
- `d_RobotEEFInit`: Initial rigid end-effector pose

**Outputs**
- `d_markersOut`: Transformed marker positions
)md";
    }
};

} // namespace assist::utils
