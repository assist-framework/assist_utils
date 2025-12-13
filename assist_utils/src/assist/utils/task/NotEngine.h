#pragma once
#include "assist/core/components/RTScheduler.h"
#include "assist/core/model/links/DataLinks.h"
#include "assist/core/model/links/Signals.h"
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

    core::Signal<core::RTEvent> d_signal;
    core::Signal<bool> d_fire;

    NotEngine()
        // : core::TaskRequirement_Connected({&d_input,&d_output})
        // : core::TaskInput_OnModification({&d_input,&d_test})
        : d_input(_init("input", "Boolean input value"))
        , d_test(_init("test", "Test boolean input"))
        , d_output(_init("output", "Inverted boolean output"))
        , d_signal(this)
        , d_fire(this)
    {
        addRequirementsConnected({&d_input,&d_output});
        addInputModification({&d_input,&d_test});

        installTask("Dynamic_task_1","This is a dynamic task")
        .addInput<core::TaskInput_OnInternalSignal<bool>>("toto", core::make_trampoline<&NotEngine::toto>(this), &d_fire)
        // .addInput<core::TaskInput_OnAnySignal>("toto", core::make_trampoline<&NotEngine::toto>(), this)
        .addRequirement<core::TaskRequirement_Connected>(&d_input)
        .addSignalOut(&d_signal,"output","dslkdfgjs")
        ;
    }

    void on_modification(core::TaskEvent_Modification* ) override {
        d_output.setValue(!d_input.getValue());
        d_fire.notify_event(true);

    }

    void on_validation(core::TaskEvent_TaskValidation* ) override {
        on_modification(nullptr);
    }

    // void toto(core::TaskEvent*) {
    void toto(bool*) {
       std::cout << "TOTO" << std::endl;
       core::RTEvent ev(0.01);
        d_signal.notify(&ev);
    }

};

class InternalTester : public core::TaskNode {
    core::Signal<core::TaskEvent> d_internal;
    core::Signal<core::TaskEvent> d_sig_out;
public:

    InternalTester() 
    : d_internal(this)
    , d_sig_out(this)
    {
        installTask("inputTask", "Task which run the internal task")
        .addInput<core::TaskInput_OnAnySignal>("input", core::make_trampoline<&InternalTester::wake_up>(this));

        installTask("internalTask", "Task running internaly")
        .addInput<core::TaskInput_OnInternalSignal<core::TaskEvent>>("internal_signal", core::make_trampoline<&InternalTester::foo>(this), &d_internal)
        .addSignalOut(&d_sig_out, "output", "Trigger if inner task has ran");
    }

    void wake_up(core::TaskEvent*) {
        std::cout << "Wakey wakey" << std::endl;;
        d_internal.notify(nullptr);
    }

    void foo(core::TaskEvent*) {
        std::cout << "Inner Task running !" << std::endl;
        d_sig_out.notify(NULL);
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
    core::SignalOut<int> d_sig;

    InOutEngine()
        : d_inout(_init(true, "inout", "InOut boolean value"))
        , d_sig(initSignal("sig"," sig"))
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

    NotEngine & m_engine;
    core::DataNode<bool> & m_obj1;
    core::DataNode<bool> & m_obj2;

    // BlockInput m_input;

    BlockEngine()
    : m_engine(add_node<NotEngine>("engine"))
    , m_obj1(add_node<core::DataNode<bool>>("bool1"))
    , m_obj2(add_node<core::DataNode<bool>>("bool2"))
    // , m_input(m_engine.d_input,this)
    {
        // add_node("engine",m_engine);
        // NotEngine * n = add_node<NotEngine>("popo");

        // auto b1 = add_data<bool>("bool1");
        // auto b2 = add_data<bool>("bool2");

        m_engine.d_input.connect(&m_obj1);
        m_engine.d_output.connect(&m_obj2);

        expose_input(&m_obj1);
        // expose_output(&m_obj2);
        expose_output(&m_engine.d_output);
        // expose_output(m_engine.getOutputSignal("output"));
    }

};

class ConnectionTester : public core::SimpleTaskNode
                       , public core::TaskPolicy<core::TaskInput_OnAnySignal, core::TaskInput_OnSignal<bool>>
{
public:
    core::DataListInput<bool> list_in;
    core::DataLinkIn<bool> link_in;
    core::DataLinkInOut<bool> link_inout;
    core::DataLinkOut<bool> link_out;
    core::DataOut<bool> data_out;
    core::SignalOut<bool> signal_out;

    ConnectionTester()
    : core::TaskInput_OnAnySignal("any_signal")
    , core::TaskInput_OnSignal<bool>("signal")
    , list_in(_init("list_in", "For testing purposes"))
    , link_in(_init("link_in", "For testing purposes"))
    , link_inout(_init(false, "link_inout", "For testing purposes"))
    , link_out(_init("link_out", "For testing purposes"))
    , data_out(_init("data_out", "For testing purposes"))
    , signal_out(initSignal("signl_out", "For testing purposes"))
    {}

    void on_any_signal() override {}
    void on_signal(bool*) override {}
};

} // namespace assist::utils
