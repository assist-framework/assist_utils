#pragma once
#include <assist/core/model/Base.h>
#include <assist/core/helper/Scheduler.h>
#include <chrono>

#include <assist/core/model/nodes/DataNode.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/TaskEvent.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/factory/ClassEntry.h>
#include <assist/utils/data/Button.h>

#include <assist/core/components/RTScheduler.h>

namespace assist::utils {

template<class T>
class AddToVector : public core::TaskNode {
    /*
     * This task allows to push_back an input element into an output vector of this element.
     */
public:
    SignalIn<core::TaskEvent_Modification> d_signal_add;
    SignalIn<core::TaskEvent_Modification> d_signal_clear;
    SignalIn<core::TaskEvent_Modification> d_signal_clear_and_add;

    DataLinkIn<T> d_inElem;
    DataLinkOut<std::vector<T> > d_outVec;
/*!
* \fn OpenCVScheduler()
* \brief Scheduler constructor
*/
    AddToVector()
    : d_signal_add(initSignal(&d_signal_add, "signal_add","signal to add input element in vector"))
    , d_signal_clear(initSignal(&d_signal_clear, "signal_clear","signal to clear output vector"))
    , d_signal_clear_and_add(initSignal(&d_signal_clear_and_add, "signal_clear_and_add","signal to clear output vector and add input elem in vector"))
    , d_inElem(initLink(&d_inElem, "inElem","dataType"))
    , d_outVec(initLink(&d_outVec, "outVec","dataType"))
	{
        installTask("add", std::bind(&AddToVector::add,this,std::placeholders::_1))
        .addInputs(core::TaskInput_OnSignal::create({&d_signal_add}))
        .addRequirements(core::TaskRequirement_Connected::create({&d_outVec,&d_inElem}))
        ;

        installTask("clear", std::bind(&AddToVector::clear,this,std::placeholders::_1))
        .addInputs(core::TaskInput_OnSignal::create({&d_signal_clear}))
        .addRequirements(core::TaskRequirement_Connected::create({&d_outVec}))
        ;

        installTask("clear_and_add", std::bind(&AddToVector::clear_and_add,this,std::placeholders::_1))
        .addInputs(core::TaskInput_OnSignal::create({&d_signal_clear_and_add}))
        .addRequirements(core::TaskRequirement_Connected::create({&d_outVec,&d_inElem}))
        ;
	}

    void add(core::TaskEvent *) {
        d_outVec.beginEdit().push_back(d_inElem.getValue());
        d_outVec.endEdit();
	}

    void clear(core::TaskEvent *) {
        d_outVec.beginEdit().clear();
        d_outVec.endEdit();
    }

    void clear_and_add(core::TaskEvent * ev) {
        clear(ev);
        add(ev);
    }

	core::LocalTask::SPtr m_task;
};
}
