#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskPolicy.h>
#include <Eigen/Dense>

namespace assist::utils {

class TransformationMatrixMultiplication : public core::TaskNode {
public:
    core::DataLinkIn<Mat4x4d> d_transformationMatrix1;
    core::DataLinkIn<Mat4x4d> d_transformationMatrix2;
    core::DataLinkOut<Mat4x4d> d_transformationMatrixOut;

    class Task_TransformationMatrixMultiplication : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_TransformationMatrixMultiplication(const core::BaseInitTask& init)
        : LocalTaskType(init) {
            m_owner = dynamic_cast<TransformationMatrixMultiplication*>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification*) override {
            Mat4x4d &ret = m_owner->d_transformationMatrixOut.beginEdit();
            Mat4x4d mat1 = m_owner->d_transformationMatrix1.getValue();
            Mat4x4d mat2 = m_owner->d_transformationMatrix2.getValue();

            for (int i = 0; i < 4; ++i)
                for (int j = 0; j < 4; ++j)
                    ret[i][j] = 0.0;

            for (int i = 0; i < 4; ++i)
                for (int j = 0; j < 4; ++j)
                    for (int k = 0; k < 4; ++k)
                        ret[i][j] += mat1[i][k] * mat2[k][j];

            m_owner->d_transformationMatrixOut.endEdit();
        }

        void on_validation(core::TaskEvent_TaskValidation* ev) override {
            on_modification(nullptr);
        }

    private:
        TransformationMatrixMultiplication* m_owner;
    };

    Task_TransformationMatrixMultiplication m_task;

    TransformationMatrixMultiplication()
    : d_transformationMatrix1(initLink(&d_transformationMatrix1, "transformationMatrix1", "First input transformation matrix"))
    , d_transformationMatrix2(initLink(&d_transformationMatrix2, "transformationMatrix2", "Second input transformation matrix"))
    , d_transformationMatrixOut(initLink(&d_transformationMatrixOut, "transformationMatrixOut", "Resulting transformation matrix after multiplication"))
    , m_task(_init("Compute", "Multiply two 4x4 transformation matrices"))
    {
        m_task.addRequirements(core::TaskRequirement_Connected::create({&d_transformationMatrix1, &d_transformationMatrix2, &d_transformationMatrixOut}));
    }

    static const char* description() {
        return "TransformationMatrixMultiplication: multiplies two 4x4 matrices and outputs the resulting matrix.";
    }
};

}
