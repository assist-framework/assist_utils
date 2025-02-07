#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::utils {

class MeshScaler : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_sourceMesh;
    core::DataLinkIn<std::vector<Vec3d>> d_targetMesh;
    core::DataLinkOut<std::vector<Vec3d>> d_sourceMeshScaled;
    core::DataLinkIn<double> d_distance;
    core::DataLinkIn<double> d_distance2;
    core::DataLinkIn<double> d_scale;

    MeshScaler()
        : d_sourceMesh(initLink(&d_sourceMesh, "mesh", "Mesh 1"))
        , d_targetMesh(initLink(&d_targetMesh, "meshTarget", "Mesh 1"))
        , d_sourceMeshScaled(initLink(&d_sourceMeshScaled, "meshScaled", "mesh Scaled"))
        , d_distance(initLink(&d_distance, "distance1", "scale"))
        , d_distance2(initLink(&d_distance2, "distance2", "scale"))
        , d_scale(initLink(&d_scale, "scale", "scale"))
    {

        installTask("ScaleByHausdorffDistance", std::bind(&MeshScaler::ScaleByHausdorffDistance,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_sourceMesh,&d_sourceMeshScaled,&d_targetMesh,
                                                                          &d_distance}))
                .addInputs(core::TaskInput_OnModification::create({&d_distance}))
                .addInputs(core::TaskInput_OnTaskValidation::create());

        installTask("ScaleManual", std::bind(&MeshScaler::scale,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_sourceMesh,&d_sourceMeshScaled,
                                                                         }))
                .addInputs(core::TaskInput_OnModification::create({&d_sourceMesh}))
                .addInputs(core::TaskInput_OnTaskValidation::create());

    }

    virtual void scale(core::TaskEvent* ) {
         std::vector<Vec3d> & meshScale = d_sourceMeshScaled.beginEdit();
         meshScale.clear();
         std::vector<Vec3d> mesh = d_sourceMesh.getValue();
         for (unsigned i = 0; i < mesh.size(); i++){/*
             meshScale.at(i)[0] = mesh.at(i)[0] * d_Scale.getValue()[0];
             meshScale.at(i)[1] = mesh.at(i)[1] * d_Scale.getValue()[1];
             meshScale.at(i)[2] = mesh.at(i)[2] * d_Scale.getValue()[2];*/
             meshScale.push_back(Vec3d(mesh.at(i)[0] * d_scale.getValue(),
                                       mesh.at(i)[1] * d_scale.getValue(),
                                       mesh.at(i)[2] * d_scale.getValue()));
         }
         d_sourceMeshScaled.endEdit();
     }




    virtual void ScaleByHausdorffDistance(core::TaskEvent* ) {
        std::vector<Vec3d> sourceMesh       = d_sourceMesh.getValue();
        std::vector<Vec3d> targetMesh       = d_targetMesh.getValue();
        std::vector<Vec3d> sourceScaledMesh = d_sourceMeshScaled.beginEdit();
        sourceScaledMesh = sourceMesh;

//        double distance = d_distance.getValue();
//        double threshold = d_threshold.getValue();
//        double learningRate = 0.5;
        upscaleMeshUsingHausdorff(sourceMesh,targetMesh,sourceScaledMesh,100,0.01);
    }

    Vec3d HadamarProduct(Vec3d node, Vec3d scale){
        Vec3d res(node[0] * scale[0], node[1] * scale[1], node[2] * scale[2]);
        return res;
    }

    double directedHausdorffDistance(const std::vector<Vec3d>& source, const std::vector<Vec3d>& target) {
        double maxDistance = 0.0;

        for (const auto& srcVertex : source) {
            double minDistance = std::numeric_limits<double>::max();
            for (const auto& tgtVertex : target) {
                double distance = (srcVertex - tgtVertex).norm();
                if (distance < minDistance) {
                    minDistance = distance;
                }
            }
            if (minDistance > maxDistance) {
                maxDistance = minDistance;
            }
        }

        return maxDistance;
    }

    // Function to compute the bidirectional Hausdorff distance
    double hausdorffDistance(const std::vector<Vec3d>& mesh1, const std::vector<Vec3d>& mesh2) {
        double d1 = directedHausdorffDistance(mesh1, mesh2);
        double d2 = directedHausdorffDistance(mesh2, mesh1);
        return std::max(d1, d2);
    }


    void upscaleMeshUsingHausdorff( const std::vector<Vec3d>& /*sourceMesh*/,
                                    const std::vector<Vec3d>& /*targetMesh*/,
                                    std::vector<Vec3d>& scaledMesh,
                                    int iterations = 10, double /*learningRate*/ = 0.01) {
        Vec3d scaleFactors(1.0, 1.0, 1.0); // Initial scale factors

        for (int iter = 0; iter < iterations; ++iter) {
            std::vector<Vec3d> transformedMesh = scaledMesh;

            // Apply scaling
            for (auto& vertex : transformedMesh) {
                vertex = HadamarProduct(vertex, scaleFactors);
            }

            // Compute current Hausdorff distance
//            double currentDistance = hausdorffDistance(transformedMesh,targetMesh);
//             double currentDistance = hausdorffDistance(transformedMesh,targetMesh);

//            std::cout << "Iteration " << iter << ": Hausdorff Distance = " << currentDistance << std::endl;

//            // Gradient approximation
//            Vec3d gradient(0.0, 0.0, 0.0);
//            Vec3d newScaleFactors = scaleFactors;
//            for (int dim = 0; dim < 3; ++dim) {
//                newScaleFactors(dim) += learningRate;
//            }

//            std::cout << "newScaleFactors:" << newScaleFactors << std::endl;
//            std::vector<Vec3d> newTransformedMesh = scaledMesh;
//            for (auto& vertex : newTransformedMesh) {
//                vertex = HadamarProduct(vertex, newScaleFactors);
//            }

//            double newDistance = hausdorffDistance(newTransformedMesh,targetMesh);
//            for (int dim = 0; dim < 3; ++dim) {
//                gradient(dim) = (newDistance - currentDistance) / learningRate;
//            }

//            // Update scale factors
//            std::cout << "Gradient:" << gradient << std::endl;
//            scaleFactors -= learningRate * gradient;

//            std::cout << "scaleFactors:" << scaleFactors << std::endl;
//            // Convergence check (if gradient is small)
//            if (gradient.norm() < 1e-6) {

//                std::cout << "Converged:" << gradient.norm() << std::endl;
//                break;
//            }
//            scaledMesh.clear();
//            for (auto& vertex : sourceMesh) {
//                Vec3d scaledVertex = HadamarProduct(vertex,scaleFactors);
//                scaledMesh.push_back(scaledVertex);
//                //            vertex = HadamarProduct(vertex,scaleFactors);
//            }
        }

        // Apply final scaling to the source mesh

    }



};

}
