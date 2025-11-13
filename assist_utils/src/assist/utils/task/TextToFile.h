#pragma once

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/type/TextFile.h>

namespace assist::utils {

class TextToFile : public core::TaskNode {
public:
    core::DataLinkOut<core::TextFile> d_textfile;
    core::DataLinkIn<double> d_in;

    // Internal task class
    class Task_TextToFile
        : public core::LocalTask<TextToFile>
        , public core::TaskRequirement<core::TaskRequirement_Connected>
        , public core::TaskInput<core::TaskInput_OnAnySignal, core::TaskInput_OnTaskValidation>
    {
    public:
        Task_TextToFile(const core::BaseInitTask & init)
            : LocalTaskType(init)
        {}

        void on_any_signal() override {
            m_owner->d_textfile.beginEdit().setText(std::to_string(m_owner->d_in.getValue()));
            m_owner->d_textfile.endEdit();

            std::cerr << m_owner->d_textfile.getValue().getText() << std::endl;
        }

        void on_validation(core::TaskEvent_TaskValidation * ev) override {
            on_any_signal();
        }
    };

    Task_TextToFile m_task;

    TextToFile()
    : d_textfile(initLink(&d_textfile, "texfile", "Output TextFile to store string data"))
    , d_in(initLink(&d_in, "script", "Input numeric value to convert to text"))
    , m_task(_init("TextToFile", "Convert a numeric input to a TextFile output upon receiving any signal"))
    {
        m_task.addRequirementsConnected({&d_textfile, &d_in});
        // Triggered by any signal, formerly d_signal
    }

    const char * getHelp() const override {
        return "TextToFile task node: converts a double input into a TextFile output when triggered by any signal.";
    }
};

}
