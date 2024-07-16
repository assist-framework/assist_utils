#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>
#include <Eigen/Dense>

namespace assist::utils {

class MeshTransformationCalculation : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_mesh1;
    core::DataLinkIn<std::vector<Vec3d>> d_mesh2;
    core::DataLinkIn<double> d_scale; // Scale factor input
    core::DataLinkOut<Vec3d> d_translation;
    core::DataLinkOut<Vec3d> d_rotation;
    core::DataLinkOut<Mat4x4d> d_transformationMatrix;

    MeshTransformationCalculation()
        : d_mesh1(initLink(&d_mesh1, "mesh1", "Mesh 1"))
        , d_mesh2(initLink(&d_mesh2, "mesh2", "Mesh 2"))
        , d_scale(initLink(&d_scale, "scale", "Scale Factor"))
        , d_translation(initLink(&d_translation, "translation", "Translation"))
        , d_rotation(initLink(&d_rotation, "rotation", "Rotation"))
        , d_transformationMatrix(initLink(&d_transformationMatrix, "transformationMatrix", "Transformation Matrix"))
    {
        installTask("Compute", std::bind(&MeshTransformationCalculation::execute, this, std::placeholders::_1))
            .addRequirements(core::TaskRequirement_Connected::create({&d_mesh1, &d_mesh2, &d_translation, &d_rotation, &d_transformationMatrix, &d_scale}))
            .addInputs(core::TaskInput_OnModification::create({&d_mesh1, &d_mesh2, &d_scale}))
            .addInputs(core::TaskInput_OnTaskValidation::create());
    }

    // Define a threshold for convergence
    const double THRESHOLD = 1e-6;
    const int MAX_ITERATIONS = 100;

    // Function to find the nearest neighbor in the target point cloud for each point in the source point cloud
    std::vector<int> findNearestNeighbors(const std::vector<Eigen::Vector3d>& source, const std::vector<Eigen::Vector3d>& target) {
        std::vector<int> nearest_neighbors;
        nearest_neighbors.reserve(source.size());
        for (const auto& point : source) {
            double min_distance = std::numeric_limits<double>::max();
            int nearest_index = -1;
            for (size_t i = 0; i < target.size(); ++i) {
                double distance = (point - target[i]).squaredNorm();
                if (distance < min_distance) {
                    min_distance = distance;
                    nearest_index = i;
                }
            }
            nearest_neighbors.push_back(nearest_index);
        }
        return nearest_neighbors;
    }

    // Function to compute the centroids of the point clouds
    Eigen::Vector3d computeCentroid(const std::vector<Eigen::Vector3d>& points) {
        Eigen::Vector3d centroid(0, 0, 0);
        for (const auto& point : points) {
            centroid += point;
        }
        centroid /= static_cast<double>(points.size());
        return centroid;
    }

    // Function to compute the transformation matrix
    Eigen::Affine3d computeTransformation(const std::vector<Eigen::Vector3d>& source, const std::vector<Eigen::Vector3d>& target) {
        // Compute the centroids
        Eigen::Vector3d centroid_source = computeCentroid(source);
        Eigen::Vector3d centroid_target = computeCentroid(target);

        // Center the point clouds
        std::vector<Eigen::Vector3d> centered_source;
        std::vector<Eigen::Vector3d> centered_target;
        for (const auto& point : source) {
            centered_source.push_back(point - centroid_source);
        }
        for (const auto& point : target) {
            centered_target.push_back(point - centroid_target);
        }

        // Compute the covariance matrix
        Eigen::Matrix3d covariance = Eigen::Matrix3d::Zero();
        for (size_t i = 0; i < centered_source.size(); ++i) {
            covariance += centered_source[i] * centered_target[i].transpose();
        }

        // Compute the Singular Value Decomposition
        Eigen::JacobiSVD<Eigen::Matrix3d> svd(covariance, Eigen::ComputeFullU | Eigen::ComputeFullV);
        Eigen::Matrix3d rotation = svd.matrixV() * svd.matrixU().transpose();

        // Handle the reflection case
        if (rotation.determinant() < 0) {
            Eigen::Matrix3d V = svd.matrixV();
            V.col(2) *= -1;
            rotation = V * svd.matrixU().transpose();
        }

        // Compute the translation
        Eigen::Vector3d translation = centroid_target - rotation * centroid_source;

        // Form the transformation matrix
        Eigen::Affine3d transformation = Eigen::Affine3d::Identity();
        transformation.linear() = rotation;
        transformation.translation() = translation;

        return transformation;
    }

    // ICP algorithm
    Eigen::Affine3d iterativeClosestPoint(std::vector<Eigen::Vector3d>& source, const std::vector<Eigen::Vector3d>& target) {
        Eigen::Affine3d transformation = Eigen::Affine3d::Identity();
        for (int iteration = 0; iteration < MAX_ITERATIONS; ++iteration) {
            // Find the nearest neighbors
            std::vector<int> nearest_neighbors = findNearestNeighbors(source, target);

            // Form the corresponding point pairs
            std::vector<Eigen::Vector3d> source_points;
            std::vector<Eigen::Vector3d> target_points;
            for (size_t i = 0; i < source.size(); ++i) {
                source_points.push_back(source[i]);
                target_points.push_back(target[nearest_neighbors[i]]);
            }

            // Compute the transformation
            Eigen::Affine3d current_transformation = computeTransformation(source_points, target_points);

            // Apply the transformation
            for (auto& point : source) {
                point = current_transformation * point;
            }

            // Accumulate the transformations
            transformation = current_transformation * transformation;

            // Check for convergence
            if (current_transformation.translation().norm() < THRESHOLD && (current_transformation.linear() - Eigen::Matrix3d::Identity()).norm() < THRESHOLD) {
                break;
            }
        }
        return transformation;
    }

    virtual void execute(core::TaskEvent*) {
        std::vector<Eigen::Vector3d> source;
        std::vector<Eigen::Vector3d> target;

        std::vector<Vec3d> source_mesh = d_mesh1.getValue();
        std::vector<Vec3d> target_mesh = d_mesh2.getValue();
        double scale_factor = d_scale.getValue();  // Get the scale factor

        int size1 = d_mesh1.getValue().size();
        int size2 = d_mesh2.getValue().size();

        for (int i = 0; i < size1; i++) {
            Eigen::Vector3d point(source_mesh.at(i)[0], source_mesh.at(i)[1], source_mesh.at(i)[2]);
            source.push_back(point);
        }

        for (int i = 0; i < size2; i++) {
            Eigen::Vector3d point(target_mesh.at(i)[0], target_mesh.at(i)[1], target_mesh.at(i)[2]);
            target.push_back(point);
        }

        // Apply ICP to compute the transformation
        Eigen::Affine3d transformation = iterativeClosestPoint(source, target);

        // Apply the scale factor to the transformation matrix
        Eigen::Matrix4d m = Eigen::Matrix4d::Identity();
        m.block<3, 3>(0, 0) = transformation.linear() * scale_factor;  // Apply scale to rotation part
        m.block<3, 1>(0, 3) = transformation.translation() * scale_factor;  // Apply scale to translation part

        Mat4x4d mat;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                mat[i][j] = m(i, j);
            }
        }

        Eigen::Vector3d translation = transformation.translation() * scale_factor;  // Apply scale to translation
        Eigen::AngleAxisd angleAxis(transformation.rotation());
        double angleInDegrees = angleAxis.angle() * 180.0 / M_PI;
        Eigen::Vector3d rotation = angleAxis.axis() * angleInDegrees;

        Vec3d trans(translation[0], translation[1], translation[2]);
        Vec3d rot(rotation[0], rotation[1], rotation[2]);

        d_transformationMatrix.setValue(mat);
        d_translation.setValue(trans);
        d_rotation.setValue(rot);
    }
};

}
