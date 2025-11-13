#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/helper/Scheduler.h>
#include <chrono>

#include <assist/core/model/nodes/DataNode.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/tasks/TaskEvent.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/factory/ClassEntry.h>

#include <assist/core/components/RTScheduler.h>

namespace assist::utils {

template<class T>
class AddToVector : public core::TaskNode {
public:
    core::DataLinkIn<T> d_inElem;
    core::DataLinkOut<std::vector<T>> d_outVec;

    // =====================================================
    // Task: Add element
    // =====================================================
    class Task_Add : public core::LocalTask<AddToVector<T>>,
                     public core::TaskRequirement<core::TaskRequirement_Connected>,
                     public core::TaskInput<core::TaskInput_OnAnySignal> {
    public:
        Task_Add(const core::BaseInitTask& init)
        : core::LocalTask<AddToVector<T>>(init) {}

        void on_any_signal() override {
            auto& vec = this->owner()->d_outVec.beginEdit();
            vec.push_back(this->owner()->d_inElem.getValue());
            this->owner()->d_outVec.endEdit();
        }
    };

    // =====================================================
    // Task: Clear vector
    // =====================================================
    class Task_Clear : public core::LocalTask<AddToVector<T>>
                     , public core::TaskRequirement<core::TaskRequirement_Connected>
                     , public core::TaskInput<core::TaskInput_OnAnySignal> {
    public:
        Task_Clear(const core::BaseInitTask& init)
        : core::LocalTask<AddToVector<T>>(init) {}

        void on_any_signal() override {
            this->owner()->d_outVec.beginEdit().clear();
            this->owner()->d_outVec.endEdit();
        }

    private:
        AddToVector* m_owner = nullptr;
    };

    // =====================================================
    // Task: Clear and Add
    // =====================================================
    class Task_ClearAndAdd
            : public core::LocalTask<AddToVector<T>>
            , public core::TaskRequirement<core::TaskRequirement_Connected>
            , public core::TaskInput<core::TaskInput_OnAnySignal> {
    public:
        Task_ClearAndAdd(const core::BaseInitTask& init)
        : core::LocalTask<AddToVector<T>>(init) {}

        void on_any_signal() override {
            // Clear
            this->owner()->d_outVec.beginEdit().clear();
            this->owner()->d_outVec.endEdit();

            // Add
            auto& vec = this->owner()->d_outVec.beginEdit();
            vec.push_back(this->owner()->d_inElem.getValue());
            this->owner()->d_outVec.endEdit();
        }
    };

    // Tasks instances
    Task_Add m_task_add;
    Task_Clear m_task_clear;
    Task_ClearAndAdd m_task_clear_and_add;

    // =====================================================
    // Constructor
    // =====================================================
    AddToVector()
    : d_inElem(initLink(&d_inElem, "inElem", "Input element to add"))
    , d_outVec(initLink(&d_outVec, "outVec", "Output vector of elements"))
    , m_task_add(_init("add", "Append input element to output vector"))
    , m_task_clear(_init("clear", "Clear all elements from the output vector"))
    , m_task_clear_and_add(_init("clear_and_add", "Clear output vector then add input element")) {

        m_task_add.addRequirementsConnected({&d_outVec, &d_inElem});
        m_task_clear.addRequirementsConnected({&d_outVec});
        m_task_clear_and_add.addRequirementsConnected({&d_outVec, &d_inElem});
    }

    // =====================================================
    // Description
    // =====================================================
    const char * getHelp() const override {
        return R"md(
Implements three independent tasks to manipulate a vector:

- **add**: Appends the current input element to the output vector.
- **clear**: Removes all elements from the output vector.
- **clear_and_add**: Clears the output vector, then appends the input element.

This node reacts to generic signals to trigger each operation.
)md";
    }
};

} // namespace assist::utils
