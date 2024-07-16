#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/TaskNode.h>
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

    virtual void execute(core::TaskEvent*) {

        Mat4x4d & ret = d_transformationMatrixOut.beginEdit();
        Mat4x4d mat1 = d_transformationMatrix1.getValue();
        Mat4x4d mat2 = d_transformationMatrix2.getValue();
        multiplyMat4x4d(mat1, mat2, ret);
        d_transformationMatrixOut.endEdit();
    }
};

}
