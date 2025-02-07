#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>
#include <Eigen/Dense>

namespace assist::utils {

class MeshTransformWithRigid : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>>  d_mesh1;
    core::DataLinkIn<Rigid3d>             d_rigid;
    core::DataLinkOut<std::vector<Vec3d>> d_mesh2;


    MeshTransformWithRigid()
        : d_mesh1(initLink(&d_mesh1, "meshIn" , "Mesh In"))
        , d_rigid(initLink(&d_rigid, "rigid"  , "Rigid"))
        , d_mesh2(initLink(&d_mesh2, "meshOut", "Mesh Out"))

    {
        installTask("Compute", std::bind(&MeshTransformWithRigid::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_mesh1,&d_mesh2,&d_rigid}))
                .addInputs(core::TaskInput_OnModification::create({&d_mesh1,&d_rigid}))
                .addInputs(core::TaskInput_OnTaskValidation::create());
    }


    virtual void execute(core::TaskEvent* ) {
        std::vector<Vec3d> & m_out = d_mesh2.beginEdit();
        m_out.clear();
        Mat4x4 matQ = d_rigid.getValue().transform();

        Mat3x3d M; //Rotation
        Vector3 p; //Translation

        //Get Rotation and Translation
        for (unsigned j=0; j<3; j++) {
            p[j]=matQ[j][3];
            for (unsigned i=0; i<3; i++)
                M[j][i] = matQ[j][i];
        }

        //Transform and push to out
        for (unsigned i=0; i<d_mesh1.getValue().size(); i++ ){
            Vec3d oldPoint = d_mesh1.getValue()[i];
            Vec3d newPoint = M * oldPoint + p;

            m_out.push_back(newPoint);
        }

        d_mesh2.endEdit();
    }


};

}
