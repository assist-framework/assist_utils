#pragma once

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/tasks/TaskPolicy.h>
#include <assist/core/type/TextFile.h>

namespace assist::utils {

class TextToFile : public core::TaskNode {
public:
    core::DataLinkOut<core::TextFile> d_textfile;
    core::DataLinkIn<double> d_in;

    // Internal task class
    class Task_TextToFile
        : public core::LocalTask<core::TaskInput_OnAnySignal, core::TaskInput_OnTaskValidation>
    {
    public:
        Task_TextToFile(const core::BaseInitTask & init)
            : LocalTaskType(init)
        {
            m_owner = dynamic_cast<TextToFile *>(init.m_owner);
        }

        void on_signal() override {
            m_owner->d_textfile.beginEdit().setText(std::to_string(m_owner->d_in.getValue()));
            m_owner->d_textfile.endEdit();

            std::cerr << m_owner->d_textfile.getValue().getText() << std::endl;
        }

        void on_validation(core::TaskEvent_TaskValidation * ev) override {
            on_signal();
        }

    private:
        TextToFile* m_owner;
    };

    Task_TextToFile m_task;

    TextToFile()
    : d_textfile(initLink(&d_textfile, "texfile", "Output TextFile to store string data"))
    , d_in(initLink(&d_in, "script", "Input numeric value to convert to text"))
    , m_task(_init("TextToFile", "Convert a numeric input to a TextFile output upon receiving any signal"))
    {
        m_task.addRequirements(core::TaskRequirement_Connected::create({&d_textfile, &d_in}));
        // Triggered by any signal, formerly d_signal
    }

    static const char* description() {
        return "TextToFile task node: converts a double input into a TextFile output when triggered by any signal.";
    }
};

}
