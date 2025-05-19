#pragma once

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/components/RTScheduler.h>
//#include <assist/core/data/DataCallback.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/type/TextFile.h>

namespace assist::utils {

class TextFileToString : public assist::core::TaskNode {
public:

    core::DataLinkIn<core::TextFile> d_texfile;
    core::DataOut<std::string> d_string;

    TextFileToString()
    : d_texfile(initLink(&d_texfile,"texfile","Signal To trigger"))
    , d_string(initDataOut(&d_string,"script","Script data")) {
        installTask("TextFileToString", std::bind(&TextFileToString::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_texfile}))
        .addInputs(core::TaskInput_OnModification::create({&d_texfile}))
        ;
    }

    void execute(core::TaskEvent *) {
        d_string.beginEdit() = d_texfile.getValue().getText();
        d_string.endEdit();
	}

};

}



