#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::utils {

class MeshScaler : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_mesh;
    core::DataLinkIn<Vec3d> d_Scale;
    core::DataLinkOut<std::vector<Vec3d>> d_meshScaled;



    MeshScaler()
        : d_mesh(initLink(&d_mesh, "mesh", "Mesh 1"))
        , d_Scale(initLink(&d_Scale, "scale", "scale"))
        , d_meshScaled(initLink(&d_meshScaled, "meshScaled", "mesh Scaled"))

    {
        installTask("Scale", std::bind(&MeshScaler::scale,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_mesh,&d_meshScaled,&d_Scale}))
                .addInputs(core::TaskInput_OnModification::create({&d_mesh}))
                .addInputs(core::TaskInput_OnTaskValidation::create());



    }


    virtual void scale(core::TaskEvent* ) {
        std::vector<Vec3d> & meshScale = d_meshScaled.beginEdit();
        meshScale.clear();
        std::vector<Vec3d> mesh = d_mesh.getValue();
        for (int i = 0; i < mesh.size(); i++){/*
            meshScale.at(i)[0] = mesh.at(i)[0] * d_Scale.getValue()[0];
            meshScale.at(i)[1] = mesh.at(i)[1] * d_Scale.getValue()[1];
            meshScale.at(i)[2] = mesh.at(i)[2] * d_Scale.getValue()[2];*/
            meshScale.push_back(Vec3d(mesh.at(i)[0] * d_Scale.getValue()[0],
                                      mesh.at(i)[1] * d_Scale.getValue()[1],
                                      mesh.at(i)[2] * d_Scale.getValue()[2]));
        }
        d_meshScaled.endEdit();
    }




};

}
