#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskInputs.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::utils {

template<class T>
struct FreezeValueTraits {
    static T copy(const T& value) { return value; }
};

// Capture the input only when the scheduler fires. The frozen output remains
// unchanged when the live input is subsequently modified.
template<class T>
class FreezeData final : public core::SimpleTaskNode,
                         public core::TaskRequirement_Connected,
                         public core::TaskInput_OnAnySignal {
public:
    static const char* getDescription() {
        return "Snapshot the connected data value on each scheduler signal";
    }

    core::DataLinkIn<T> d_input;
    core::DataOut<T> d_frozen;

    FreezeData()
        : core::TaskInput_OnAnySignal("scheduler", "Signal that captures one input snapshot")
        , d_input(_init("inputDataToFreeze", "Live input value"))
        , d_frozen(_init("freezeData", "Last captured value")) {
        addRequirementsConnected({&d_input});
    }

protected:
    void on_any_signal() override {
        if (d_input.isValid())
            d_frozen.setValue(FreezeValueTraits<T>::copy(d_input.getValue()));
    }
};

} // namespace assist::utils
