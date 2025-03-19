#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>
#include <algorithm>
#include <numeric>
namespace assist::utils {

class MarkersMoveWithRigid : public core::TaskNode {

private:
    bool m_init = false;
     std::vector<Vec3d> relPos;
public:
    core::DataLinkIn<bool> d_init;
    core::DataLinkIn<std::vector<Vec3d>> d_markersIn;
    core::DataLinkIn<Rigid3d> d_RobotEEFInit;
    core::DataLinkIn<Rigid3d> d_RobotEEF;
    core::DataLinkOut<std::vector<Vec3d>> d_markersOut;



    MarkersMoveWithRigid()
        : d_markersIn(initLink(&d_markersIn, "d_markersIn", "Input Markers"))
        , d_init(initLink(&d_init, "d_init", "Init"))
        , d_RobotEEF(initLink(&d_RobotEEF, "d_RobotEEF", "EEF"))
        , d_RobotEEFInit(initLink(&d_RobotEEFInit, "d_RobotEEFInit", "EEF Init"))
        , d_markersOut(initLink(&d_markersOut, "d_markersOut", "Output Markers"))

    {
        installTask("moveMarkers", std::bind(&MarkersMoveWithRigid::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_markersIn,&d_RobotEEF,&d_markersOut}))
                .addInputs(core::TaskInput_OnModification::create({&d_RobotEEF}))
                .addInputs(core::TaskInput_OnTaskValidation::create());

        installTask("initialize", std::bind(&MarkersMoveWithRigid::initializeRelativePositions,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_markersIn,&d_RobotEEFInit,&d_init}))
//                .addRequirements(core::TaskRequirement_DataValid::create({&d_markersIn,&d_RobotEEFInit}))
                .addInputs(core::TaskInput_OnTaskValidation::create());

    }

    void initializeRelativePositions(core::TaskEvent* ) {
        if (!m_init && d_init.getValue()){
            std::cout << "Init" << std::endl;
            Quat initialRotationInverse = d_RobotEEFInit.getValue().getOrientation().inverse();
            Vector3 initialTranslation = d_RobotEEFInit.getValue().getCenter();
            Mat3x3d M; //Rotation Matrix
            initialRotationInverse.toMatrix(M);


            for (size_t i = 0; i < d_markersIn.getValue().size(); ++i) {
                Vec3d worldVec(d_markersIn.getValue()[i]);
                Vec3d localVec = M * (worldVec - initialTranslation);
                relPos.push_back(localVec);
            }
            m_init = true;
        }
    }

     void execute(core::TaskEvent* ) {
        if (m_init){
            std::cout << "Move Markers" << std::endl;
            Quat rotation = d_RobotEEF.getValue().getOrientation();
            Vec3d translation = d_RobotEEF.getValue().getCenter();
            Mat3x3d M; //Rotation
            rotation.toMatrix(M);

            auto & newPos = d_markersOut.beginEdit();
            newPos.clear();
            for (size_t i = 0; i < relPos.size(); i++) {
                Vec3d localVec(relPos[i]);
                Vec3d pos = M * localVec + translation;
                newPos.push_back(pos);

            }

            d_markersOut.endEdit();
        }
    }


};



}
