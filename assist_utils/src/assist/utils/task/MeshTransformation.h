#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>
#include <Eigen/Dense>

namespace assist::utils {

class MeshTransformation : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_mesh1;
    core::DataLinkIn<Mat4x4d> d_transformationMatrix;
    core::DataLinkOut<std::vector<Vec3d>> d_mesh2;


    MeshTransformation()
        : d_mesh1(initLink(&d_mesh1, "mesh1", "Mesh 1"))
        , d_transformationMatrix(initLink(&d_transformationMatrix, "transformationMatrix", "transformationMatrix"))
        , d_mesh2(initLink(&d_mesh2, "mesh2", "mesh 2"))

    {
        installTask("Compute", std::bind(&MeshTransformation::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_mesh1,&d_mesh2,&d_transformationMatrix}))
                .addInputs(core::TaskInput_OnModification::create({&d_mesh1,&d_transformationMatrix}))
                .addInputs(core::TaskInput_OnTaskValidation::create());
    }

    void transformMesh(const std::vector<Eigen::Vector3d>& mesh, const Mat4x4d & transformationMatrix, std::vector<Eigen::Vector3d>& transformedMesh) {

        Eigen::Affine3d transformation = vectorToAffine3d(transformationMatrix);
        transformedMesh.clear();
        for (const auto& node : mesh) {
            transformedMesh.push_back(transformation * node);
        }
    }

    Eigen::Affine3d vectorToAffine3d(const Mat4x4d & matrix) {
//        std::cout <<"Error Here:" << std::endl;
        Eigen::Matrix4d mat;
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++)
                mat(i,j) = matrix[i][j];
        }
        return Eigen::Affine3d(mat);
    }
    virtual void execute(core::TaskEvent* ) {

        std::vector<Eigen::Vector3d> source;
        std::vector<Eigen::Vector3d> target;
        std::vector<Vec3d> source_mesh = d_mesh1.getValue();


        int size1 = d_mesh1.getValue().size();
//        int size2 = d_mesh2.getValue().size();

        for (int i = 0; i < size1; i++){
            Eigen::Vector3d point(source_mesh.at(i)[0],source_mesh.at(i)[1],source_mesh.at(i)[2]);
            source.push_back(point);
        }


        Mat4x4d transformMat = d_transformationMatrix.getValue();

        transformMesh(source,transformMat,target);
//        std::cout << target.size() << std::endl;

        //Convert Eigen to Assist
        std::vector<Vec3d> & target_mesh = d_mesh2.beginEdit();
        target_mesh.clear();
        for (int i = 0; i < size1; i++){
            Vec3d point(target[i][0],target[i][1],target[i][2]);
            target_mesh.push_back(point);
        }

//        //Set to out link


        d_mesh2.endEdit();

    }




};

}
