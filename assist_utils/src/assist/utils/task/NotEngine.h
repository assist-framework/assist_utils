#pragma once
#include "assist/core/components/RTScheduler.h"
#include "assist/core/model/links/DataLinks.h"
#include "assist/core/model/tasks/TaskEvent.h"
#include "assist/core/model/tasks/TaskInputs.h"
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/nodes/BlockNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/helper/Scheduler.h>
#include <iostream>

namespace assist::utils {

//--------------------
// NotEngine: inverts a boolean value
//--------------------
class NotEngine : public core::SimpleTaskNode
                , public core::TaskPolicy<core::TaskRequirement_Connected,core::TaskInput_OnModification,core::TaskInput_OnTaskValidation>
{
public:
    core::DataLinkIn<bool>  d_input;
    core::DataLinkIn<bool>  d_test;
    core::DataLinkOut<bool> d_output;

    NotEngine()
        : d_input(_init("input", "Boolean input value"))
        , d_test(_init("test", "Test boolean input"))
        , d_output(_init("output", "Inverted boolean output"))
    {
        addRequirementsConnected({&d_input,&d_output});
        addInputModification({&d_input,&d_test});

        installTask("Dynamic_task_1","This is a dynamic task")
        .addInput<core::TaskInput_OnAnySignal>("toto",core::make_trampoline<&NotEngine::toto>(),this)
        .addRequirement<core::TaskRequirement_Connected>(&d_input)
        ;
    }

    void on_modification(core::TaskEvent_Modification* ) override {
        d_output.setValue(!d_input.getValue());
    }

    void on_validation(core::TaskEvent_TaskValidation* ) override {
        on_modification(nullptr);
    }

    void toto(core::TaskEvent*) {
//        std::cout << "TOTO" << std::endl;
    }
};

//--------------------
// InOutEngine: propagates a boolean value (InOut)
//--------------------
class InOutEngine : public core::SimpleTaskNode
                  , public core::TaskPolicy<core::TaskRequirement_Connected,core::TaskInput_OnModification,core::TaskInput_OnTaskValidation>
{
public:
    core::DataLinkInOut<bool> d_inout;
    core::DataListInput<bool> d_list;
    core::SignalOut<int> d_sig;

    InOutEngine()
        : d_inout(_init(true, "inout", "InOut boolean value"))
        , d_list(_init("list", "Boolean list input"))
        , d_sig(_init("sig"," sig"))
    {
        addInputModification({&d_inout});
    }

    void on_modification(core::TaskEvent_Modification* ) override {
        bool val = d_inout.getValue();
        d_inout.setValue(val); // propagate unchanged
    }

    void on_validation(core::TaskEvent_TaskValidation* ) override {
        on_modification(nullptr);
    }
};

//--------------------
// PrintSignal: prints the received signal
//--------------------
class PrintSignal : public core::SimpleTaskNode,
                    public core::TaskPolicy<core::TaskInput_OnAnySignal, core::TaskInput_OnSignal<core::TaskEvent_Modification>,core::TaskInput_OnSignal<core::RTEvent>>
{
public:

    PrintSignal()
    : core::TaskInput_OnAnySignal("any_signal")
    , core::TaskInput_OnSignal<core::TaskEvent_Modification>("signal")
    , core::TaskInput_OnSignal<core::RTEvent>("signal") {}

    // Triggered when ANY signal arrives
    void on_any_signal() override {
        std::cout << "PRINT SIGNAL: signal triggered" << std::endl;
    }

    // Triggered on a specific RTEvent signal
    void on_signal(core::RTEvent*) override {
        std::cout << "PRINT RT SIGNAL: signal triggered" << std::endl;
    }

    void on_signal(core::TaskEvent_Modification*) override {
        std::cout << "PRINT MODIF SIGNAL: signal triggered" << std::endl;
    }
};



class BlockEngine : public core::BlockNode {
public:

    BlockEngine() {
        NotEngine * n = add_node<NotEngine>("notEngine");

        auto b = add_data<bool>("bool1");

        n->d_printLog.connect(b);
    }

};

} // namespace assist::utils
