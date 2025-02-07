#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>
#include <Eigen/Dense>

namespace assist::utils {

class TransformationMatrixMultiplication : public core::TaskNode {
public:
    core::DataLinkIn<Mat4x4d> d_transformationMatrix1;
    core::DataLinkIn<Mat4x4d> d_transformationMatrix2;
    core::DataLinkOut<Mat4x4d> d_transformationMatrixOut;

    TransformationMatrixMultiplication()
        : d_transformationMatrix1(initLink(&d_transformationMatrix1, "transformationMatrix1", "transformationMatrix 1"))
        , d_transformationMatrix2(initLink(&d_transformationMatrix2, "transformationMatrix2", "transformationMatrix 2"))
        , d_transformationMatrixOut(initLink(&d_transformationMatrixOut, "transformationMatrixOut", "Transformation Matrix Out"))
    {
        installTask("Compute", std::bind(&TransformationMatrixMultiplication::execute, this, std::placeholders::_1))
            .addRequirements(core::TaskRequirement_Connected::create({&d_transformationMatrix1, &d_transformationMatrix2, &d_transformationMatrixOut}))
            .addInputs(core::TaskInput_OnModification::create({&d_transformationMatrix1, &d_transformationMatrix2}))
            .addInputs(core::TaskInput_OnTaskValidation::create());
    }

    void multiplyMat4x4d(const Mat4x4d& A, const Mat4x4d& B, Mat4x4d& result) {

        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                result[i][j] = 0.0;
            }
        }

        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                for (int k = 0; k < 4; ++k) {
                    result[i][j] += A[i][k] * B[k][j];
                }
            }
        }
    }

//    bool invertMat4x4d(const Mat4x4d& input, Mat4x4d& inverse) {
//        Mat4x4d aug;
//        // Create augmented matrix
//        for (int i = 0; i < 4; ++i) {
//            for (int j = 0; j < 4; ++j) {
//                aug[i][j] = input[i][j];
//                aug[i][j + 4] = (i == j) ? 1.0 : 0.0;
//            }
//        }

//        // Perform Gaussian elimination
//        for (int i = 0; i < 4; ++i) {
//            // Find the pivot
//            double pivot = aug[i][i];
//            if (pivot == 0) {
//                // Matrix is singular and cannot be inverted
//                return false;
//            }
//            for (int j = 0; j < 8; ++j) {
//                aug[i][j] /= pivot;
//            }
//            // Eliminate the column
//            for (int k = 0; k < 4; ++k) {
//                if (k != i) {
//                    double factor = aug[k][i];
//                    for (int j = 0; j < 8; ++j) {
//                        aug[k][j] -= factor * aug[i][j];
//                    }
//                }
//            }
//        }

//        // Extract the inverse matrix
//        for (int i = 0; i < 4; ++i) {
//            for (int j = 0; j < 4; ++j) {
//                inverse[i][j] = aug[i][j + 4];
//            }
//        }

//        return true;
//    }

    virtual void execute(core::TaskEvent*) {

        Mat4x4d & ret = d_transformationMatrixOut.beginEdit();
        Mat4x4d mat1 = d_transformationMatrix1.getValue();
        Mat4x4d mat2 = d_transformationMatrix2.getValue();

//        Mat4x4d inverse2;
//        if (!invertMat4x4d(mat2, inverse2)) {
//            std::cout << "Matrix 2 is singular and cannot be inverted." << std::endl;
//        }
//        else{
            multiplyMat4x4d(mat1, mat2, ret);
            d_transformationMatrixOut.endEdit();
//        }
    }
};

}
