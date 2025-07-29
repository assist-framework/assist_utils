#pragma once
#include <assist/core/model/Base.h>
#include <assist/core/helper/Scheduler.h>
#include <chrono>

#include <assist/core/model/nodes/DataNode.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/factory/ClassEntry.h>

#include <assist/core/components/RTScheduler.h>

namespace assist::utils {

template<class T>
class VectorItemSelection : public core::TaskNode {
public:

    Params<unsigned> p_id;
	DataLinkIn<std::vector<T> > d_inVec;
	DataLinkOut<T> d_outElem;
    DataLinkOut<std::vector<T>> d_outElemVec;
/*!
* \fn OpenCVScheduler()
* \brief Scheduler constructor
*/
	VectorItemSelection()
	: p_id(initParams(&p_id,(unsigned) 0, "elemId","elemId"))
	, d_inVec(initLink(&d_inVec, "inVec","dataType"))
	, d_outElem(initLink(&d_outElem, "outElem","dataType"))
    , d_outElemVec(initLink(&d_outElemVec, "outElemVec","dataType"))

	{
//        m_task = installTask("select", std::bind(&VectorItemSelection::execute,this,std::placeholders::_1))
//                .template addInputs<TaskInput_OnModification::create({&d_inVec})
//				.template addInputs<TaskInput_OnTaskValidation >()
//				.template addRequirements<TaskRequirement_Connected ::create({&d_inVec,&d_outElem});
        installTask("select", std::bind(&VectorItemSelection::execute,this,std::placeholders::_1))
        .addInputs(core::TaskInput_OnModification::create({&d_inVec}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        .addRequirements(core::TaskRequirement_Connected::create({&d_inVec,&d_outElem}))
        ;

        installTask("selectVec", std::bind(&VectorItemSelection::executeVec,this,std::placeholders::_1))
        .addInputs(core::TaskInput_OnModification::create({&d_inVec}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        .addRequirements(core::TaskRequirement_Connected::create({&d_inVec,&d_outElemVec}))
        ;

//        p_id.signal_modification.add_callback([this](){
//            m_task.execute(ev);
//        });
	}

    void execute(core::TaskEvent *) {
		if(d_inVec.getValue().size()>p_id.getValue())
		{
			d_outElem.setValue(d_inVec.getValue()[p_id.getValue()]);
		}
	}

    void executeVec(core::TaskEvent *) {
        if(d_inVec.getValue().size()>p_id.getValue())
        {
            std::vector<T> outVec;
            outVec.push_back(d_inVec.getValue()[p_id.getValue()]);
            d_outElemVec.setValue(outVec);
        }
    }


	core::LocalTask::SPtr m_task;
};
}
