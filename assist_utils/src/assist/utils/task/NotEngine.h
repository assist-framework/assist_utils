#pragma once

#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/model/links/Signals.h>
#include <assist/core/model/tasks/TaskEvent.h>
#include <assist/core/model/tasks/TaskInputs.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/nodes/BlockNode.h>
#include <assist/core/model/nodes/DataNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/core/model/links/Interface.h>
#include <iostream>

namespace assist::utils {

class DoThatInterface {
public:
    virtual void doThat() const = 0;
};


class RealImpl : public core::SimpleTaskNode,
                 public core::ExposeInterface<RealImpl, DoThatInterface> {
public:

    RealImpl() {
        std::cout << "REAL IMPL " << this << std::endl;
    }


    //Api exposed (using the derived implementation)
    void doThat() const override {
        std::cout << "I DO THAT" << std::endl;
    }


};

class OtherInterface {
public:
    virtual ~OtherInterface() {}
};

class AccessorRealImpl : public core::SimpleTaskNode,
                         public core::TaskInput_OnAnySignal,
                         public core::TaskRequirement_Connected {
public:

    DataLinkIn<DoThatInterface> m_link;


    AccessorRealImpl()
    : core::TaskInput_OnAnySignal("any","trigger the task")
    , core::TaskRequirement_Connected(&m_link)
    , m_link(_init("interface","accessor to interface"))
    {}


    //Api exposed (using the derived implementation)
    void on_any_signal() override {
        std::cout << &m_link.getValue() << std::endl;
        m_link.getValuePtr()->doThat();
    }

//    void doSomething() {}

};



//--------------------
// NotEngine: inverts a boolean value
//--------------------
class NotEngine : public core::SimpleTaskNode
                , public core::TaskRequirement_Connected,public core::TaskInput_OnModification,public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkIn<bool>  d_input;
    core::DataLinkOut<bool> d_output;
//    DataOut<bool> d_test_bool;

    NotEngine()
        : core::TaskRequirement_Connected(&d_input,&d_output)
        , core::TaskInput_OnModification(&d_input)
        , d_input(_init("input", "Boolean input value"))
        , d_output(_init("output", "Inverted boolean output"))
//        , d_test_bool(_init("test","test bool"))
    {
//        addRequirementsConnected({&d_input,&d_output});
//        addInputModification({&d_input});

        // installTask("Dynamic_task_1","This is a dynamic task")
        // .addInput<core::TaskInput_OnInternalSignal<bool>>("toto", core::make_trampoline<&NotEngine::toto>(this), &d_fire)
        // // .addInput<core::TaskInput_OnAnySignal>("toto", core::make_trampoline<&NotEngine::toto>(), this)
        // .addRequirement<core::TaskRequirement_Connected>(&d_input)
        // .addSignalOut(&d_signal,"output","dslkdfgjs")
        // ;

//        installTask("storeLambda", "Stores lambda")
//        .addRequirement<core::TaskRequirement_Connected>(&d_input)
//        .addInput<core::TaskInput_OnModification>(core::make_trampoline<&NotEngine::storeLambda>(this), &d_input);
    }

//    void storeLambda(core::TaskEvent_Modification* ) {
//        d_test_bool.setValue(d_input.getValue());
//    }

    void on_modification(core::TaskEvent_Modification* ) override {
        d_output.setValue(!d_input.getValue());
    }

    void on_validation(core::TaskEvent_TaskValidation* ) override {
        on_modification(nullptr);
    }

};

class InternalTester : public core::TaskNode {
public:    
    core::InternalSignal<bool> d_internal;

    class TaskWakeUp : public core::LocalTask
                     , public core::TaskInput_OnAnySignal {
    public:
        bool & m_val;
        core::InternalSignal<bool> & d_internal;

        TaskWakeUp(core::InitTask<InternalTester> const& init)
        : LocalTask(init)
        , core::TaskInput_OnAnySignal("input", "Signal running the task")
        , m_val(init.owner->m_val)
        , d_internal(init.owner->d_internal)
        {}

        void on_any_signal() override {
            std::cout << "Wakey wakey" << std::endl;;
            m_val = !m_val;
            d_internal.notify_event(m_val);
        }
    } task_wake_up;

    class TaskFoo : public core::LocalTask
                  , public core::TaskInput_OnSignal<bool>
                  , public core::TaskInput_OnSignal<int> {
    public:

        core::SignalOut<int> d_sig_out;

        TaskFoo(core::InitTask<InternalTester> const& init)
        : LocalTask(init)
        , core::TaskInput_OnSignal<bool>("interal","internal signal")
        , core::TaskInput_OnSignal<int>("toto","internal signal")
        , d_sig_out(_init("output", "Trigger if inner task has ran"))
        {
            onSignal<bool>().connect(&init.owner->d_internal);
        }

        void on_signal(bool * ev) override {
            std::cout << "Inner Task running !" << *ev << std::endl;
            if (*ev) d_sig_out.notify_event(1);
            else d_sig_out.notify_event(2);
        }

        void on_signal(int * ) override {
        }


    } task_foo;

    InternalTester() 
    : d_internal(this)
    , task_wake_up(_init("inputTask", "Task which run the internal task"))
    , task_foo(_init("internalTask", "Task running internaly"))
    , m_val(false) 
    {}

private:
    bool m_val;
};

//--------------------
// InOutEngine: propagates a boolean value (InOut)
//--------------------
class InOutEngine : public core::SimpleTaskNode
                  , public core::TaskRequirement_Connected
                  , public core::TaskInput_OnModification
                  , public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkInOut<bool> d_inout;
    core::SignalOut<int> d_sig;

    InOutEngine()
        : d_inout(_init(true, "inout", "InOut boolean value"))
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
                    public core::TaskInput_OnAnySignal,
                    public core::TaskInput_OnSignal<core::TaskEvent_Modification>,
                    public core::TaskInput_OnSignal<core::RTEvent>
{
public:

    PrintSignal()
    : core::TaskInput_OnAnySignal("any_signal","Signal running the task")
    , core::TaskInput_OnSignal<core::TaskEvent_Modification>("signal_mod","Signal running the task")
    , core::TaskInput_OnSignal<core::RTEvent>("signal_rt","Signal running the task")
    {}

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

    NotEngine & m_engine1;
    NotEngine & m_engine2;
    NotEngine & m_engine3;

    core::DataNode<bool> & m_data;
    // core::DataNode<bool> & m_obj2;

    // BlockInput m_input;

    BlockEngine()
    : m_engine1(init_node("engine1"))
    , m_engine2(init_node("engine2"))
    , m_engine3(init_node("engine3"))
    , m_data(init_node("data"))
    // , m_input(m_engine.d_input,this)
    {
        // add_node("engine",m_engine);
        // NotEngine * n = add_node<NotEngine>("popo");

        // auto b1 = add_data<bool>("bool1");
        // auto b2 = add_data<bool>("bool2");

        // m_engine.d_input.connect(&m_obj1);
        m_engine1.d_output.connect(&m_data);
        m_engine2.d_output.connect(&m_data);
        m_engine3.d_output.connect(&m_data);

        // expose_input(&m_obj1);
        // expose_output(&m_obj2);
        expose_output(&m_data);
        // expose_output(m_engine.getOutputSignal("output"));

        create_multiplex_InputLink<bool>("in_mux",
                                         {&m_engine1.d_input,&m_engine2.d_input,&m_engine3.d_input});
    }

};

class ParentInternalTester : public core::SimpleTaskNode
                           , public core::TaskInput_OnAnySignal
                           , public core::TaskInput_OnSignal<bool> {
public:

    core::DataLinkInOut<bool> d_parent_inout;

    ParentInternalTester()
    : core::TaskInput_OnAnySignal("any_signal","Signal running the task")
    , core::TaskInput_OnSignal<bool>("signal","Signal running the task")
    , d_parent_inout(_init("p","test code generation"))
    {}

};


class ConnectionTester : public ParentInternalTester {
public:
    core::DataListInput<bool> list_in;
    core::DataListOutput<int> list_out;

    core::DataLinkIn<bool> link_in;
    core::DataLinkInOut<bool> link_inout;
    core::DataLinkOut<bool> link_out;

    core::DataIn<bool> data_in;
    core::DataOut<bool> data_out;

    core::SignalOut<bool> signal_out;

    ConnectionTester()
    : list_in(_init("list_in", "For testing purposes"))
    , list_out(_init("list_out", "For testing purposes"))
    , link_in(_init("link_in", "For testing purposes"))
    , link_inout(_init(false, "link_inout", "For testing purposes"))
    , link_out(_init("link_out", "For testing purposes"))
    , data_in(_init("data_in", "For testing purposes"))
    , data_out(_init("data_out", "For testing purposes"))
    , signal_out(_init("signl_out", "For testing purposes"))
    {}

    virtual ~ConnectionTester() {
        std::cerr << "DELETE ConnectionTester()" << std::endl;
    }

    void on_any_signal() override {
        for (unsigned i=0;i<list_out.size();i++) {
            list_out.beginEdit(i) = i;
            list_out.endEdit(i);
        }
    }

    void on_signal(bool*) override {}

    // void init() override {
        // std::cout << "CONNTECTABLE in ConnectionTester" << std::endl;
        // for (auto c : getConnectable()) {
        //     std::cout << " - " << c->getName() << std::endl;
        // }
    // }
};

} // namespace assist::utils
