#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::utils {

class CibleCheck : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_cible;
    core::DataLinkIn<Vec3d> d_target;
    core::DataLinkIn<double> d_threshold;
    core::DataLinkIn<bool> d_skinTrajDone;
    core::DataLinkOut<double> d_difference;
    core::DataLinkOut<bool> d_switch;

    // =====================================================
    // Task: Check if cible is within threshold of target
    // =====================================================
    class Task_Check : public core::LocalTask<CibleCheck>,
                       public core::TaskRequirement<core::TaskRequirement_Connected>,
                       public core::TaskInput<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_Check(const core::BaseInitTask& init)
        : LocalTaskType(init) {}

        void on_modification(core::TaskEvent_Modification*) override { execute(); }
        void on_validation(core::TaskEvent_TaskValidation*) override { execute(); }

    private:
        void execute() {
            if (!owner()->m_status) {
                const auto& cible = owner()->d_cible.getValue();
                const auto& target = owner()->d_target.getValue();
                double diff = (cible[0] - target).norm();

                owner()->m_status = (diff <= owner()->d_threshold.getValue()) &&
                                    owner()->d_skinTrajDone.getValue();

                owner()->d_difference.setValue(diff);
                owner()->d_switch.setValue(owner()->m_status);
            }
        }
    };

    Task_Check m_task_check;

    // =====================================================
    // Constructor
    // =====================================================
    CibleCheck()
        : d_cible(initLink(&d_cible, "cible", "Reference points"))
        , d_target(initLink(&d_target, "target", "Target point"))
        , d_threshold(initLink(&d_threshold, "threshold", "Distance threshold"))
        , d_skinTrajDone(initLink(&d_skinTrajDone, "skinTrajDone", "Trajectory completed flag"))
        , d_difference(initLink(&d_difference, "difference", "Computed difference"))
        , d_switch(initLink(&d_switch, "switch", "True if within threshold"))
        , m_task_check(_init("Check", "Check if first cible point is within threshold of target"))
    {
        m_task_check.addRequirementsConnected({&d_cible, &d_target, &d_difference, &d_switch, &d_threshold, &d_skinTrajDone});
        m_task_check.addInputModification({ &d_cible, &d_target });
    }

    virtual void init() override {
        m_status = false;
    }

    // =====================================================
    // Description
    // =====================================================
    const char * getHelp() const override {
        return R"md(
Checks if the first point of `cible` is within `threshold` distance from `target`.

**Inputs**
- `cible`: Reference points vector.
- `target`: Target point to compare.
- `threshold`: Maximum allowed distance.
- `skinTrajDone`: Flag indicating trajectory completion.

**Outputs**
- `difference`: Computed distance between first `cible` point and `target`.
- `switch`: True if distance <= threshold and trajectory done.
)md";
    }

private:
    bool m_status = false;
};

} // namespace assist::utils
