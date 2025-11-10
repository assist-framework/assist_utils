#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <Eigen/Dense>

namespace assist::utils {

class MeshTransformationCalculation : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_mesh1;
    core::DataLinkIn<std::vector<Vec3d>> d_mesh2;
    core::DataLinkOut<Vec3d> d_translation;
    core::DataLinkOut<Vec3d> d_rotation;
    core::DataLinkOut<Mat4x4d> d_transformationMatrix;

    class Task_Compute
            : public core::LocalTask<MeshTransformationCalculation>
            , public core::TaskRequirement<core::TaskRequirement_Connected>
            , public core::TaskInput<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_Compute(const core::BaseInitTask& init)
        : LocalTaskType(init) {}

        void on_modification(core::TaskEvent_Modification*) override { execute(); }
        void on_validation(core::TaskEvent_TaskValidation*) override { execute(); }

    private:
        const double THRESHOLD = 1e-6;
        const int MAX_ITERATIONS = 100;

        void execute() {
            auto& owner = *m_owner;

            // Convert meshes to Eigen
            std::vector<Eigen::Vector3d> source, target;
            for (const auto& v : owner.d_mesh1.getValue()) source.push_back(Eigen::Vector3d(v[0], v[1], v[2]));
            for (const auto& v : owner.d_mesh2.getValue()) target.push_back(Eigen::Vector3d(v[0], v[1], v[2]));

            // Apply ICP
            Eigen::Affine3d transformation = iterativeClosestPoint(source, target);

            // Fill transformation matrix
            Eigen::Matrix4d m = Eigen::Matrix4d::Identity();
            m.block<3, 3>(0, 0) = transformation.linear();
            m.block<3, 1>(0, 3) = transformation.translation();

            Mat4x4d mat;
            for (int i = 0; i < 4; ++i)
                for (int j = 0; j < 4; ++j)
                    mat[i][j] = m(i, j);

            owner.d_transformationMatrix.setValue(mat);

            Eigen::Vector3d translation = transformation.translation();
            Eigen::AngleAxisd angleAxis(transformation.rotation());
            double angleInDegrees = angleAxis.angle() * 180.0 / M_PI;
            Eigen::Vector3d rotation = angleAxis.axis() * angleInDegrees;

            owner.d_translation.setValue(Vec3d(translation[0], translation[1], translation[2]));
            owner.d_rotation.setValue(Vec3d(rotation[0], rotation[1], rotation[2]));
        }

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

        Eigen::Vector3d computeCentroid(const std::vector<Eigen::Vector3d>& points) {
            Eigen::Vector3d centroid(0, 0, 0);
            for (const auto& p : points) centroid += p;
            centroid /= static_cast<double>(points.size());
            return centroid;
        }

        Eigen::Affine3d computeTransformation(const std::vector<Eigen::Vector3d>& source, const std::vector<Eigen::Vector3d>& target) {
            Eigen::Vector3d centroid_source = computeCentroid(source);
            Eigen::Vector3d centroid_target = computeCentroid(target);

            std::vector<Eigen::Vector3d> centered_source, centered_target;
            for (size_t i = 0; i < source.size(); ++i) {
                centered_source.push_back(source[i] - centroid_source);
                centered_target.push_back(target[i] - centroid_target);
            }

            Eigen::Matrix3d covariance = Eigen::Matrix3d::Zero();
            for (size_t i = 0; i < centered_source.size(); ++i)
                covariance += centered_source[i] * centered_target[i].transpose();

            Eigen::JacobiSVD<Eigen::Matrix3d> svd(covariance, Eigen::ComputeFullU | Eigen::ComputeFullV);
            Eigen::Matrix3d rotation = svd.matrixV() * svd.matrixU().transpose();
            if (rotation.determinant() < 0) {
                Eigen::Matrix3d V = svd.matrixV();
                V.col(2) *= -1;
                rotation = V * svd.matrixU().transpose();
            }

            Eigen::Vector3d translation = centroid_target - rotation * centroid_source;

            Eigen::Affine3d transform = Eigen::Affine3d::Identity();
            transform.linear() = rotation;
            transform.translation() = translation;
            return transform;
        }

        Eigen::Affine3d iterativeClosestPoint(std::vector<Eigen::Vector3d>& source, const std::vector<Eigen::Vector3d>& target) {
            Eigen::Affine3d transformation = Eigen::Affine3d::Identity();
            for (int iteration = 0; iteration < MAX_ITERATIONS; ++iteration) {
                std::vector<int> nearest_neighbors = findNearestNeighbors(source, target);

                std::vector<Eigen::Vector3d> source_points, target_points;
                for (size_t i = 0; i < source.size(); ++i) {
                    source_points.push_back(source[i]);
                    target_points.push_back(target[nearest_neighbors[i]]);
                }

                Eigen::Affine3d current_transformation = computeTransformation(source_points, target_points);

                for (auto& point : source) point = current_transformation * point;

                transformation = current_transformation * transformation;

                if (current_transformation.translation().norm() < THRESHOLD &&
                    (current_transformation.linear() - Eigen::Matrix3d::Identity()).norm() < THRESHOLD) {
                    break;
                }
            }
            return transformation;
        }
    };

    Task_Compute m_task_compute{_init("Compute", "Compute ICP transformation between two meshes")};

    MeshTransformationCalculation()
        : d_mesh1(initLink(&d_mesh1, "mesh1", "Source mesh"))
        , d_mesh2(initLink(&d_mesh2, "mesh2", "Target mesh"))
        , d_translation(initLink(&d_translation, "translation", "Computed translation"))
        , d_rotation(initLink(&d_rotation, "rotation", "Computed rotation"))
        , d_transformationMatrix(initLink(&d_transformationMatrix, "transformationMatrix", "Computed 4x4 transformation"))
    {
        m_task_compute.addRequirementsConnected({
            &d_mesh1, &d_mesh2, &d_translation, &d_rotation, &d_transformationMatrix
        });
        m_task_compute.addInputModification({ &d_mesh1, &d_mesh2 });
    }

    const char * getHelp() const override {
        return "MeshTransformationCalculation";
    }
};

} // namespace assist::utils
