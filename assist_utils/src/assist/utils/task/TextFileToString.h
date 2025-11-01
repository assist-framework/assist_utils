#pragma once

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/tasks/TaskPolicy.h>
#include <assist/core/type/TextFile.h>

namespace assist::utils {

class TextFileToString : public core::TaskNode {
public:

    core::DataLinkIn<core::TextFile> d_texfile;
    core::DataOut<std::string> d_string;

    // Internal task class
    class Task_TextFileToString
        : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation>
    {
    public:
        Task_TextFileToString(const core::BaseInitTask & init)
            : LocalTaskType(init)
        {
            m_owner = dynamic_cast<TextFileToString *>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification *) override {
            m_owner->d_string.beginEdit() = m_owner->d_texfile.getValue().getText();
            m_owner->d_string.endEdit();
        }

        void on_validation(core::TaskEvent_TaskValidation * ev) override {
            on_modification(nullptr);
        }

    private:
        TextFileToString* m_owner;
    };

    Task_TextFileToString m_task;

    TextFileToString()
    : d_texfile(initLink(&d_texfile, "texfile", "Input text file to convert to string"))
    , d_string(initDataOut(&d_string, "script", "Output string containing file text"))
    , m_task(_init("TextFileToString", "Convert a TextFile input to a string output"))
    {
        m_task.addRequirements(core::TaskRequirement_Connected::create({&d_texfile}));
        m_task.addInputModification({&d_texfile});
    }

    static const char* description() {
        return "TextFileToString task node: converts a TextFile input into a std::string output.";
    }
};

}
