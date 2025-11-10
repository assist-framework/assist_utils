#pragma once
#include "assist/core/model/links/DataLinks.h"
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/helper/Scheduler.h>
#include <iostream>

namespace assist::utils {

//--------------------
// NotEngine: inverts a boolean value
//--------------------
class NotEngine : public core::TaskNode {
public:
    core::DataLinkIn<bool>  d_input;
    core::DataLinkIn<bool>  d_test;
    core::DataLinkOut<bool> d_output;

    class Task_Not : public core::LocalTask<NotEngine>
                   , public core::TaskRequirement<core::TaskRequirement_Connected>
                   , public core::TaskInput<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_Not(const core::BaseInitTask & init)
        : LocalTaskType(init) {}

        void on_modification(core::TaskEvent_Modification* ) override {
            bool val = m_owner->d_input.getValue();
            m_owner->d_output.setValue(!val);
        }

        void on_validation(core::TaskEvent_TaskValidation* ) override {
            on_modification(nullptr);
        }
    };

    Task_Not m_task;

    NotEngine()
        : d_input(initLink(&d_input, "input", "Boolean input"))
        , d_test(initLink(&d_test, "test", "Inverted boolean output"))
        , d_output(initLink(&d_output, "output", "Inverted boolean output"))
        , m_task(_init("NotTask", "Invert input boolean"))
    {
        m_task.addRequirementsConnected({&d_input,&d_output});
        m_task.addInputModification({&d_input,&d_test});
    }

    const char * getHelp() const override {
        return "NotEngine: Inverts a boolean input and outputs the result.";
    }
};

//--------------------
// InOutEngine: propagates a boolean value (InOut)
//--------------------
class InOutEngine : public core::TaskNode {
public:
    core::DataLinkInOut<bool> d_inout;
    core::DataListInput<bool> d_list;

    class Task_Propagate : public core::LocalTask<InOutEngine>
                         , public core::TaskRequirement<core::TaskRequirement_Connected>
                         , public core::TaskInput<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_Propagate(const core::BaseInitTask & init)
        : LocalTaskType(init) {}

        void on_modification(core::TaskEvent_Modification* ) override {
            bool val = m_owner->d_inout.getValue();
            m_owner->d_inout.setValue(val); // propagate unchanged
        }

        void on_validation(core::TaskEvent_TaskValidation* ) override {
            on_modification(nullptr);
        }
    };

    Task_Propagate m_task;

    InOutEngine()
    : d_inout(initLink(&d_inout, "inout", "InOut boolean value"))
    , d_list(initLink(&d_list, "list","a list"))
    , m_task(_init("PropagateTask", "Propagate boolean value"))
    {
        m_task.addRequirementsConnected({&d_inout});
        m_task.addInputModification({&d_inout});
    }

    const char * getHelp() const override {
        return "InOutEngine: Propagates a boolean InOut value.";
    }
};

//--------------------
// PrintSignal: prints the received signal
//--------------------
class PrintSignal : public core::TaskNode {
public:

    class Task_PrintSignal : public core::LocalTask<PrintSignal>
                           , public core::TaskRequirement<>
                           , public core::TaskInput<core::TaskInput_OnAnySignal> {
    public:
        Task_PrintSignal(const core::BaseInitTask & init)
        : LocalTaskType(init) {}

        void on_signal() override {
            std::cout << "PRINT SIGNAL: "
                      << "signal triggered" // simplified
                      << std::endl;
        }
    };

    Task_PrintSignal m_task;

    PrintSignal()
    : m_task(_init("PrintSignalTask", "Print a received signal"))
    {
    }

    const char * getHelp() const override {
        return "PrintSignal: prints a message when any signal is received.";
    }
};

} // namespace assist::utils
