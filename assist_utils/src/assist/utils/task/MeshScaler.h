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
    core::DataLinkIn<std::vector<Vec3d>> d_meshTarget;
    core::DataLinkIn<Vec3d> d_Scale;
    core::DataLinkOut<std::vector<Vec3d>> d_meshScaled;
    core::DataLinkIn<double> d_distance;
    core::DataLinkIn<double> d_newDistance;
    core::DataLinkIn<double> d_threshold;
    core::DataLinkIn<double> d_volumeSource;
    core::DataLinkIn<double> d_volumeTarget;


    MeshScaler()
        : d_mesh(initLink(&d_mesh, "mesh", "Mesh 1"))
        , d_meshTarget(initLink(&d_meshTarget, "meshTarget", "Mesh 1"))
        , d_Scale(initLink(&d_Scale, "scale", "scale"))
        , d_distance(initLink(&d_distance, "distance", "scale"))
        , d_newDistance(initLink(&d_newDistance, "new distance", "new distance"))
        , d_threshold(initLink(&d_threshold, "threshold", "threshold"))
        , d_meshScaled(initLink(&d_meshScaled, "meshScaled", "mesh Scaled"))
        , d_volumeSource(initLink(&d_volumeSource, "d_volumeSource", "Source's Volume"))
        , d_volumeTarget(initLink(&d_volumeTarget, "d_volumeTarget", "Target's Volume"))

    {
        //        installTask("Scale", std::bind(&MeshScaler::scale,this,std::placeholders::_1))
        //                .addRequirements(core::TaskRequirement_Connected::create({&d_mesh,&d_meshScaled,&d_Scale}))
        //                .addInputs(core::TaskInput_OnModification::create({&d_mesh}))
        //                .addInputs(core::TaskInput_OnTaskValidation::create());

        installTask("ScaleByHausdorffDistance", std::bind(&MeshScaler::ScaleByHausdorffDistance,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_mesh,&d_meshScaled,&d_meshTarget,
                                                                          &d_distance, &d_newDistance}))
                .addInputs(core::TaskInput_OnModification::create({&d_distance}))
                .addInputs(core::TaskInput_OnTaskValidation::create());

    }


    //    virtual void scale(core::TaskEvent* ) {
    //        std::vector<Vec3d> & meshScale = d_meshScaled.beginEdit();
    //        meshScale.clear();
    //        std::vector<Vec3d> mesh = d_mesh.getValue();
    //        for (int i = 0; i < mesh.size(); i++){
    //            meshScale.push_back(Vec3d(mesh.at(i)[0] * d_Scale.getValue()[0],
    //                                      mesh.at(i)[1] * d_Scale.getValue()[1],
    //                                      mesh.at(i)[2] * d_Scale.getValue()[2]));
    //        }
    //        d_meshScaled.endEdit();
    //    }

    virtual void ScaleByHausdorffDistance(core::TaskEvent* ) {
        std::vector<Vec3d> mesh        = d_mesh.getValue();
        std::vector<Vec3d> meshTarget  = d_meshTarget.getValue();
        std::vector<Vec3d> & meshScale   = d_meshScaled.beginEdit();
        double distance = d_distance.getValue();
        double threshold = d_threshold.getValue();
        double scale = d_volumeSource.getValue() / d_volumeTarget.getValue() ;
        double learningRate = 0.5;
        meshScale.clear();
        upscaleMeshUsingHausdorff(mesh,meshTarget,meshScale,10,0.05);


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


    void upscaleMeshUsingHausdorff(      std::vector<Vec3d>& sourceMesh,
                                         const std::vector<Vec3d>& targetMesh,
                                         std::vector<Vec3d>& scaledMesh,
                                         int iterations = 10, double learningRate = 0.01) {
        Vec3d scaleFactors(1.0, 1.0, 1.0); // Initial scale factors

        for (int iter = 0; iter < iterations; ++iter) {
            std::vector<Vec3d> transformedMesh = sourceMesh;

            // Apply scaling
            for (auto& vertex : transformedMesh) {
                vertex = HadamarProduct(vertex, scaleFactors);
            }

            // Compute current Hausdorff distance
            double currentDistance = d_distance.getValue();
            std::cout << "Iteration " << iter << ": Hausdorff Distance = " << currentDistance << std::endl;

            // Gradient approximation
            Vec3d gradient(0.0, 0.0, 0.0);
            Vec3d newScaleFactors = scaleFactors;
            for (int dim = 0; dim < 3; ++dim) {
                newScaleFactors(dim) += learningRate;
            }

            std::cout << "newScaleFactors:" << newScaleFactors << std::endl;
            std::vector<Vec3d> newTransformedMesh = scaledMesh;
            for (auto& vertex : newTransformedMesh) {
                vertex = HadamarProduct(vertex, newScaleFactors);
            }

            double newDistance = d_newDistance.getValue();
            for (int dim = 0; dim < 3; ++dim) {
                gradient(dim) = (newDistance - currentDistance) / learningRate;
            }

            // Update scale factors
            std::cout << "Gradient:" << gradient << std::endl;
            scaleFactors -= learningRate * gradient;

            std::cout << "scaleFactors:" << scaleFactors << std::endl;
            // Convergence check (if gradient is small)
            if (gradient.norm() < 1e-6) {
                std::cout << "Converged" << std::endl;
                break;
            }
        }

        // Apply final scaling to the source mesh
        scaledMesh.clear();
        for (auto& vertex : sourceMesh) {
            Vec3d scaledVertex = HadamarProduct(vertex,scaleFactors);
            scaledMesh.push_back(scaledVertex);
            //            vertex = HadamarProduct(vertex,scaleFactors);
        }
    }



};

}
