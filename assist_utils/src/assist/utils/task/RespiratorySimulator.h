#pragma once

#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>
#include <cmath>

namespace assist::utils {

class RespiratorySimulator : public core::TaskNode {
public:
    SignalIn<core::RTEvent> d_scheduler;
    core::DataLinkIn<std::vector<Vec3d>> d_markers;
    core::DataLinkOut<std::vector<Vec3d>> d_markersOut;
    core::DataLinkIn<double> d_amplitude;
    core::DataLinkIn<double> d_dx;
    core::DataLinkIn<bool> d_start;

    RespiratorySimulator()
    : d_scheduler(initSignal(&d_scheduler, "scheduler", "Scheduler"))
    , d_markers(initLink(&d_markers, "markers", "Markers"))
    , d_markersOut(initLink(&d_markersOut, "markersOut", "markersOut"))
    , d_amplitude(initLink(&d_amplitude, "amplitude", "amplitude"))
    , d_dx(initLink(&d_dx, "d_dx", "small displacement"))
    , d_start(initLink(&d_start, "start", "Start moving gel"))
	{
        installTask("Compute", std::bind(&RespiratorySimulator::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_markers,&d_amplitude,&d_markersOut,&d_dx,&d_start}))
        .addInputs(core::TaskInput_OnSignal::create({&d_scheduler}))
        .addInputs(core::TaskInput_OnTaskValidation::create());
    }

    virtual void init() override{
        direction = 1;
        displacementDist = 0;
        if (d_dx.isConnected())
            dx = d_dx.getValue();
        else
            dx = 0.0;
    }

    virtual void execute(core::TaskEvent* ) {
//         std::cout << "EXECUTE" << std::endl;
        if (d_start.getValue()){
        std::vector<Vec3d> & markersOut = d_markersOut.beginEdit();
        std::vector<Vec3d> markersIn =  d_markers.getValue();
        markersOut.resize(d_markers.getValue().size());

        displacementDist += dx * direction;

        for (std::size_t i = 0; i < d_markers.getValue().size(); i++)
        {
                   markersOut[i][0] = markersIn[i][0];
                   markersOut[i][1] = markersIn[i][1] + displacementDist;
                   markersOut[i][2] = markersIn[i][2];

        }

        // std::cout << "displacementDist:  " << displacementDist << std::endl;
        // std::cout << "direction       :  " << direction << std::endl;
        //change direction

        if (std::abs(displacementDist) >= d_amplitude.getValue())
        {
            direction*=-1;
//            displacementDist = 0;
        }

        d_markersOut.endEdit();


        }
    }
private:
    int    direction;
    double displacementDist;
    double dx;
};

}
