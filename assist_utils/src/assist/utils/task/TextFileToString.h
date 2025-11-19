#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/type/TextFile.h>

namespace assist::utils {

class TextFileToString : public core::SimpleTaskNode
                       , public core::TaskPolicy<core::TaskRequirement_Connected,core::TaskInput_OnModification,core::TaskInput_OnTaskValidation> {
public:

    core::DataLinkIn<core::TextFile> d_texfile;
    core::DataOut<std::string> d_string;

    TextFileToString()
        : d_texfile(_init("texfile", "Input text file to convert to string"))
        , d_string(_init("script", "Output string containing file text"))
    {
        addRequirementsConnected({&d_texfile});
        addInputModification({&d_texfile});
    }

    void on_modification(core::TaskEvent_Modification*) override {
        d_string.beginEdit() = d_texfile.getValue().getText();
        d_string.endEdit();
    }

    void on_validation(core::TaskEvent_TaskValidation*) override {
        on_modification(nullptr);
    }
};

}
