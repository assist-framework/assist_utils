#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/type/TextFile.h>

namespace assist::utils {

class TextToFile : public core::SimpleTaskNode
                 , public core::TaskRequirement_Connected,public core::TaskInput_OnAnySignal,public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkOut<core::TextFile> d_textfile;
    core::DataLinkIn<double> d_in;

    TextToFile()
    : core::TaskInput_OnAnySignal(this, "signal","Signal running the task")
    , d_textfile(_init("textfile", "Output TextFile to store string data"))
    , d_in(_init("script", "Input numeric value to convert to text"))
    {
        addRequirementsConnected({&d_textfile, &d_in});
        // No specific modification inputs since trigger is via any signal
    }

    void on_any_signal() override {
        d_textfile.beginEdit().setText(std::to_string(d_in.getValue()));
        d_textfile.endEdit();
        std::cerr << d_textfile.getValue().getText() << std::endl;
    }

    void on_validation(core::TaskEvent_TaskValidation*) override {
        on_any_signal();
    }
};

}
