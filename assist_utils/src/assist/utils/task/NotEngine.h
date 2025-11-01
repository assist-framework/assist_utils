#pragma once
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/tasks/TaskPolicy.h>
#include <assist/core/helper/Scheduler.h>
#include <iostream>

namespace assist::utils {

//--------------------
// NotEngine: inverts a boolean value
//--------------------
class NotEngine : public core::TaskNode {
public:
    core::DataLinkIn<bool>  d_input;
    core::DataLinkOut<bool> d_output;

    class Task_Not : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_Not(const core::BaseInitTask & init)
        : LocalTaskType(init) {
            m_owner = dynamic_cast<NotEngine*>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification* ) override {
            bool val = m_owner->d_input.getValue();
            m_owner->d_output.setValue(!val);
        }

        void on_validation(core::TaskEvent_TaskValidation* ) override {
            on_modification(nullptr);
        }

    private:
        NotEngine* m_owner;
    };

    Task_Not m_task;

    NotEngine()
        : d_input(initLink(&d_input, "input", "Boolean input"))
        , d_output(initLink(&d_output, "output", "Inverted boolean output"))
        , m_task(_init("NotTask", "Invert input boolean"))
    {
        m_task.addRequirements(core::TaskRequirement_Connected::create({&d_input,&d_output}));
        m_task.addInputModification({&d_input});
    }

    static const char * description() {
        return "NotEngine: Inverts a boolean input and outputs the result.";
    }
};

//--------------------
// InOutEngine: propagates a boolean value (InOut)
//--------------------
class InOutEngine : public core::TaskNode {
public:
    core::DataLinkInOut<bool> d_inout;

    class Task_Propagate : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_Propagate(const core::BaseInitTask & init)
        : LocalTaskType(init) {
            m_owner = dynamic_cast<InOutEngine*>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification* ) override {
            bool val = m_owner->d_inout.getValue();
            m_owner->d_inout.setValue(val); // propagate unchanged
        }

        void on_validation(core::TaskEvent_TaskValidation* ) override {
            on_modification(nullptr);
        }

    private:
        InOutEngine* m_owner;
    };

    Task_Propagate m_task;

    InOutEngine()
        : d_inout(initLink(&d_inout, "inout", "InOut boolean value"))
        , m_task(_init("PropagateTask", "Propagate boolean value"))
    {
        m_task.addRequirements(core::TaskRequirement_Connected::create({&d_inout}));
        m_task.addInputModification({&d_inout});
    }

    static const char * description() {
        return "InOutEngine: Propagates a boolean InOut value.";
    }
};

//--------------------
// PrintSignal: prints the received signal
//--------------------
class PrintSignal : public core::TaskNode {
public:

    class Task_PrintSignal : public core::LocalTask<core::TaskInput_OnAnySignal> {
    public:
        Task_PrintSignal(const core::BaseInitTask & init)
        : LocalTaskType(init) {
            m_owner = dynamic_cast<PrintSignal*>(init.m_owner);
        }

        void on_signal() override {
            std::cout << "PRINT SIGNAL: "
                      << "signal triggered" // simplified
                      << std::endl;
        }

    private:
        PrintSignal* m_owner;
    };

    Task_PrintSignal m_task;

    PrintSignal()
    : m_task(_init("PrintSignalTask", "Print a received signal"))
    {
    }

    static const char * description() {
        return "PrintSignal: prints a message when any signal is received.";
    }
};

} // namespace assist::utils
