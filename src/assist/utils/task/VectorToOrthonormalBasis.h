#pragma once

#include <assist/core/model/TaskNode.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/RigidTypes.h>

namespace assist::utils  {

class VectorToOrthonormalBasis : public core::TaskNode {
public:

     core::DataLinkIn <std::vector<Vec3d>> d_inPoints;
     core::DataLinkOut<Rigid3d> d_outRigid;
     core::DataLinkOut<std::vector<Vec3d>> d_debugPoints;

     VectorToOrthonormalBasis()
     : d_inPoints(initLink(&d_inPoints, "d_inPoints", "d_inPoints"))
     , d_outRigid(initLink(&d_outRigid, "d_outRigid", "d_outRigid"))
     , d_debugPoints(initLink(&d_debugPoints,"debugPoints","debugPoints for openGL rendering"))
     {
         installTask("ComputeBase", std::bind(&VectorToOrthonormalBasis::ComputeBase,this,std::placeholders::_1))
                 .addRequirements<core::TaskRequirement_Connected>({&d_inPoints,&d_outRigid})
                 .addInputs<core::TaskInput_OnEvent<core::TaskEvent_Modification> >({&d_inPoints})
                 .addInputs<core::TaskInput_OnTaskValidation >();
     }

     void ComputeBase(core::TaskEvent*){

         std::cout << "Compute Base" << std::endl;

         if (!(d_inPoints.getValue().size() == 2))
             return;

         Vec3d p1 = d_inPoints.getValue().at(0);
         Vec3d p2 = d_inPoints.getValue().at(1);
         Vec3d X = p2 - p1;
         X/=X.norm();

         Vec3d Y{X.y(),-X.x(),0};
         Y/=Y.norm();

         Vec3d Z{-X.z()*Y.y(), X.z()*Y.x(),X.x()*Y.y()-X.y()*Y.x()};
         Z/=Z.norm();

         Mat3x3 Rotation;
         for (unsigned i=0 ; i<3; i++){
             Rotation[i][0] = X[i];
             Rotation[i][1] = Y[i];
             Rotation[i][2] = Z[i];
         }

         std::cout << "Rotation Matrix: " << Rotation << std::endl;

         Quat q;
         q.fromMatrix(Rotation);
         std::cout << "Quaternion: " << q << std::endl;

         Rigid3d outputRigid{p1,q};
         d_outRigid.setValue(outputRigid);
         std::cout << "Rigid3d: " << outputRigid << std::endl;


         if(d_debugPoints.isConnected())
             d_debugPoints.setValue(std::vector{p1,p2});

     }



};

}
