#pragma once
#include "assist/core/components/RTScheduler.h"
#include "assist/core/model/links/DataLinks.h"
#include "assist/core/model/tasks/TaskEvent.h"
#include "assist/core/model/tasks/TaskInputs.h"
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/helper/Scheduler.h>
#include <iostream>

namespace assist::utils {

//--------------------
// NotEngine: inverts a boolean value
//--------------------
class NotEngine : public core::SimpleTaskNode
                , public core::TaskRequirement<core::TaskRequirement_Connected/*,core::TaskRequirement_DataValid*/>
                , public core::TaskInput<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation>
{
public:
    core::DataLinkIn<bool>  d_input;
    core::DataLinkIn<bool>  d_test;
    core::DataLinkOut<bool> d_output;

    NotEngine()
        : d_input(_init("input", "Boolean input"))
        , d_test(_init("test", "Inverted boolean output"))
        , d_output(_init("output", "Inverted boolean output"))
    {
        addRequirementsConnected({&d_input,&d_output});
        // addRequirementsDataValid({&d_input});
        addInputModification({&d_input,&d_test});
    }

    void on_modification(core::TaskEvent_Modification* ) override {
        bool val = d_input.getValue();
        d_output.setValue(!val);
    }

    void on_validation(core::TaskEvent_TaskValidation* ) override {
        on_modification(nullptr);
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

        void on_any_signal() override {
            std::cout << "PRINT SIGNAL: "
                      << "signal triggered" // simplified
                      << std::endl;
        }
    };

    class Task_PrintSingleSignal : public core::LocalTask<PrintSignal>
                           , public core::TaskRequirement<>
                           , public core::TaskInput<
                            core::TaskInput_OnSignal<core::RTEvent>
                            , core::TaskInput_OnSignal<core::TaskEvent_Modification>
                            > {
    public:
        Task_PrintSingleSignal(const core::BaseInitTask & init)
        : LocalTaskType(init) {}

        void on_signal(core::RTEvent*) override {
            std::cout << "PRINT RT SIGNAL: "
                      << "signal triggered" // simplified
                      << std::endl;
        }
        void on_signal(core::TaskEvent_Modification*) override {
            std::cout << "PRINT Modif SIGNAL: "
                      << "signal triggered" // simplified
                      << std::endl;
        }
    };

    Task_PrintSignal m_task;
    Task_PrintSingleSignal m_task2;

    PrintSignal()
    : m_task(_init("PrintSignalTask", "Print a received signal"))
    , m_task2(_init("PrintSingleSignalTask", "Print a specific received signal"))
    {
    }

    const char * getHelp() const override {
        return "PrintSignal: prints a message when any signal is received.";
    }
};

} // namespace assist::utils
