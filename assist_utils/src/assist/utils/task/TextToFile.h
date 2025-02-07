#pragma once

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/components/RTScheduler.h>
//#include <assist/core/data/DataCallback.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/type/TextFile.h>

namespace assist::utils {

class TextToFile : public assist::core::TaskNode {
public:
    SignalIn<TaskEvent_Any> d_signal;
    core::DataLinkOut<core::TextFile> d_textfile;
    core::DataLinkIn<double> d_in;

    TextToFile()
    : d_signal(initSignal(&d_signal, "signal","Simulation data"))
    , d_textfile(initLink(&d_textfile,"texfile","Signal To trigger"))
    , d_in(initLink(&d_in,"script","Script data"))
    {
        installTask("TextToFile", std::bind(&TextToFile::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_textfile,&d_in}))
        .addInputs(core::TaskInput_OnSignal::create({&d_signal}))
        ;
    }

    void execute(core::TaskEvent *) {
        d_textfile.beginEdit().setText(std::to_string(d_in.getValue())); //std::to_string(d_in.getValue())
        std::cerr << d_textfile.getValue().getText() << std::endl;
    }

};

}
