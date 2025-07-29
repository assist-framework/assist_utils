#pragma once
#include <assist/core/model/Base.h>
#include <assist/core/helper/Scheduler.h>
#include <chrono>

#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/nodes/DataNode.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/TaskPolicy.h>

#include <assist/core/components/RTScheduler.h>

namespace assist::utils {

class NotEngine : public core::TaskNode {
public:

    DataLinkIn<bool> d_input;
    DataLinkOut<bool> d_output;

    DataLinkInOut<bool> d_input2;
//    DataLinkOut<bool> d_output2;

//    Params<bool> d_trigger;

/*!
* \fn OpenCVScheduler()
* \brief Scheduler constructor
*/
	NotEngine()
    : d_input(initLink(&d_input, "input", "link to scheduling data"))
    , d_output(initLink(&d_output, "output", "Number of ms ellapsed between updates"))
    , d_input2(initLink(&d_input2, "input2", "link to scheduling data"))
//    , d_output2(initLink(&d_output2, "output2", "Number of ms ellapsed between updates"))
//    , d_trigger(initParams(&d_trigger, "trigger", "Number of ms ellapsed between updates"))
    {
        installTask("Not engine", std::bind(&NotEngine::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_output,&d_input}))
//        .addRequirements(core::TaskRequirement_DataValid::create({&d_input}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
//        .addInputs(core::TaskInput_OnDataValidation::create({&d_input}))
        .addInputs(core::TaskInput_OnModification::create({&d_input}))
        ;

//        d_trigger.signal_modification.add_callback([this](){
//            execute(NULL);
//        });


//        installTask("Not engine 2", std::bind(&NotEngine::execute2,this,std::placeholders::_1))
//        .addRequirements(core::TaskRequirement_Connected::create({&d_output2,&d_input2}))
//        .addRequirements(core::TaskRequirement_DataValid::create({&d_input2}))
//        .addInputs(core::TaskInput_OnTaskValidation::create())
////        .addInputs(TaskInput_OnDataValidation::create({&d_output,&d_input})
//        .addInputs(core::TaskInput_OnModification::create({&d_input2,&d_trigger}))
//        ;

//        installTask("inout", [this](TaskEvent::SPtr){serr <<"INOUT"<< sendl;})
//        .addInputs( TaskInput_OnDataValidation::create({&d_inout});

//        installTask("input", [this](TaskEvent::SPtr){sout <<"INPUT"<< sendl;})
//        .addInputs( TaskInput_OnDataValidation::create({&d_input});

//        installTask("output", [this](TaskEvent::SPtr){std::cout <<"OUTPUT"<<std::endl;})
//        .addInputs( TaskInput_OnDataValidation::create({&d_input});

//        installTask("input valid", [this](TaskEvent::SPtr){std::cout <<"INPUT"<<std::endl;})
//        .addInputs( TaskInput_OnDataValidation::create({&d_input})

//		.addRequirements(TaskRequirement_DataValid>(std::list<BaseLink*>{&d_input})
//		.addInputs( TaskInput_OnTaskValidation >();
    }

    virtual ~NotEngine() {}

    void execute(core::TaskEvent * ev) {
        std::cout << "TASK NOT ENGINE EXECUTED in:" << core::helper::NameDecoder::decodeClassName(*ev->getTypeInfo()) << " : " << d_input.getValue() << " out:" << d_output.getValue() << std::endl;

        std::cout << "NMODIFS in:" << d_input.getLinked()->getNbModification() << " out:" << d_output.getLinked()->getNbModification() << std::endl;
//        d_output.beginEdit().p_validity.setValue(!d_input.getValue().p_validity.getValue());
//        d_output.endEdit();
        d_output.setValue(! d_input.getValue());

        std::cout << "END in:" << d_input.getValue() << " out:" << d_output.getValue() << std::endl;
	}

//    void execute2(core::TaskEvent * ev) {
//        std::cout << "TASK NOT ENGINE 2 EXECUTED in:" << core::helper::NameDecoder::decodeClassName(*ev->getTypeInfo()) << " : " << d_input2.getValue() << " out:" << d_output2.getValue() << std::endl;

//        std::cout << "NMODIFS in:" << d_input2.getLinked()->getNbModification() << " out:" << d_output2.getLinked()->getNbModification() << std::endl;
////        d_output.beginEdit().p_validity.setValue(!d_input.getValue().p_validity.getValue());
////        d_output.endEdit();
//        d_output2.setValue(! d_input2.getValue());

//        std::cout << "END in:" << d_input2.getValue() << " out:" << d_output2.getValue() << std::endl;
//    }

};

class InOutEngine : public core::TaskNode {
public:

    DataLinkInOut<bool> d_inout;

    InOutEngine()
    : d_inout(initLink(&d_inout, "bool", "link to scheduling data"))
    {

    }
};


class PrintSignal : public core::TaskNode {
public:

    SignalIn<TaskEvent_Any> d_signal;

    PrintSignal()
    : d_signal(initSignal(&d_signal, "signal", "link to scheduling data"))
    {
        installTask("PRINT SIGNAL", std::bind(&PrintSignal::execute,this,std::placeholders::_1))
//        .addRequirements(core::TaskRequirement_Connected::create({&d_signal}))
        .addInputs(core::TaskInput_OnSignal::create({&d_signal}))
        ;
    }

    void execute(core::TaskEvent * ev) {
        std::cout << "PRINT SIGNAL:" << core::helper::NameDecoder::decodeClassName(*ev->getTypeInfo()) << std::endl;
    }
};

}
