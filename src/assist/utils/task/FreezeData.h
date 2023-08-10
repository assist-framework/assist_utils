#pragma once

#include <assist/core/model/TaskNode.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::utils {

template<class T>
class FreezeData : public core::TaskNode {
public:

    core::DataLinkIn<core::DataRTScheduler> d_scheduler;
    core::DataLinkIn<T> d_inputDataToFreeze;
    core::DataLinkOut<T> d_freezeData;

    FreezeData()
    : d_scheduler(initLink(&d_scheduler,"scheduler","scheduler"))
    , d_inputDataToFreeze(initLink(&d_inputDataToFreeze,"inputDataToFreeze","inputDataToFreeze"))
    , d_freezeData(initLink(&d_freezeData, "freezeData", "freezeData"))
    {
        installTask("FreezeData", std::bind(&FreezeData::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_inputDataToFreeze,&d_freezeData}))
        .addInputs(core::TaskInput_OnModification::create({&d_scheduler}))
        ;
    }

    virtual void execute(core::TaskEvent *){
        d_freezeData.setValue(d_inputDataToFreeze.getValue());
    }

};

}
