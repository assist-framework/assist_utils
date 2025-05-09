#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::utils {

class CibleCheck : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_cible;
    core::DataLinkIn<Vec3d> d_target;
    core::DataLinkIn<double> d_threshold;
    core::DataLinkIn<bool> d_skinTrajDone;
    core::DataLinkOut<double> d_difference;
    core::DataLinkOut<bool> d_switch;


    CibleCheck()
        : d_cible(initLink(&d_cible, "cible", "Cible"))
        , d_target(initLink(&d_target, "target", "Target"))
        , d_threshold(initLink(&d_threshold, "threshold", "Threshold"))
        , d_skinTrajDone(initLink(&d_skinTrajDone, "skinTrajDone", "Threshold"))
        , d_difference(initLink(&d_difference, "d_difference", "mesh 2"))
        , d_switch(initLink(&d_switch, "d_switch", "Differences"))

    {
        installTask("check", std::bind(&CibleCheck::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_cible,&d_target,&d_difference,&d_switch,&d_threshold,
                                                                          &d_skinTrajDone}))
                .addInputs(core::TaskInput_OnModification::create({&d_cible,&d_target}))
                .addInputs(core::TaskInput_OnTaskValidation::create());
    }

    virtual void init() override{
        m_status = false;
    }


    virtual void execute(core::TaskEvent* ) {
        if (!m_status){
            double diff = (d_cible.getValue()[0]-d_target.getValue()).norm();
            m_status = (diff <= d_threshold.getValue()) && d_skinTrajDone.getValue();
            d_switch.setValue(m_status);
            d_difference.setValue(diff);
        }

    }

private:
    bool m_status;
};

}
