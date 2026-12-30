#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/model/links/DataOut.h>
#include <assist/core/model/tasks/TaskInputs.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::utils {

// Capture the input only on the explicit sampling event. Between events the
// output retains its previous value, including its initial default value.
template<class T>
class SampleData : public core::SimpleTaskNode,
                   public core::TaskInput_OnAnySignal,
                   public core::TaskRequirement_Connected {
public:
    core::DataLinkIn<T> d_input;
    core::DataOut<T> d_output;

    SampleData()
        : core::TaskInput_OnAnySignal("sample", "Capture the current input")
        , core::TaskRequirement_Connected(&d_input)
        , d_input(_init("input", "Data sampled at each event"))
        , d_output(_init(T{}, "output", "Last sampled value"))
    {}

    void on_any_signal() override
    {
        if (d_input.isConnected() && d_output.getValue() != d_input.getValue())
            d_output.setValue(d_input.getValue());
    }
};

} // namespace assist::utils
