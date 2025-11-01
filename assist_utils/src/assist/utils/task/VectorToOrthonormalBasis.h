#pragma once

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/tasks/TaskPolicy.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/RigidTypes.h>
#include <iostream>

namespace assist::utils {

class VectorToOrthonormalBasis : public core::TaskNode {
public:

    core::DataLinkIn<std::vector<Vec3d>> d_inPoints;
    core::DataLinkOut<Rigid3d> d_outRigid;
    core::DataLinkOut<std::vector<Vec3d>> d_debugPoints;

    class Task_ComputeBase : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_ComputeBase(const core::BaseInitTask& init)
        : LocalTaskType(init) {
            m_owner = dynamic_cast<VectorToOrthonormalBasis*>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification*) override {
            auto& inPoints = m_owner->d_inPoints.getValue();
            if (inPoints.size() != 2)
                return;

            Vec3d p1 = inPoints[0];
            Vec3d p2 = inPoints[1];

            Vec3d X = p2 - p1;
            X /= X.norm();

            Vec3d Y{X.y(), -X.x(), 0};
            Y /= Y.norm();

            Vec3d Z{-X.z()*Y.y(), X.z()*Y.x(), X.x()*Y.y() - X.y()*Y.x()};
            Z /= Z.norm();

            Mat3x3 Rotation;
            for (unsigned i = 0; i < 3; i++) {
                Rotation[i][0] = X[i];
                Rotation[i][1] = Y[i];
                Rotation[i][2] = Z[i];
            }

            Quat q;
            q.fromMatrix(Rotation);

            Rigid3d outputRigid{p1, q};
            m_owner->d_outRigid.setValue(outputRigid);

            if (m_owner->d_debugPoints.isConnected())
                m_owner->d_debugPoints.setValue(std::vector{p1, p2});
        }

        void on_validation(core::TaskEvent_TaskValidation* ev) override {
            on_modification(nullptr);
        }

    private:
        VectorToOrthonormalBasis* m_owner;
    };

    Task_ComputeBase m_task;

    VectorToOrthonormalBasis()
    : d_inPoints(initLink(&d_inPoints, "inPoints", "Input points to define the basis"))
    , d_outRigid(initLink(&d_outRigid, "outRigid", "Output rigid transformation representing the orthonormal basis"))
    , d_debugPoints(initLink(&d_debugPoints, "debugPoints", "Optional output for visualization of input points"))
    , m_task(_init("ComputeBase", "Compute an orthonormal basis from two input points"))
    {
        m_task.addRequirements(core::TaskRequirement_Connected::create({&d_inPoints, &d_outRigid}));
    }

    static const char* description() {
        return "VectorToOrthonormalBasis: computes an orthonormal basis from two 3D points and outputs a corresponding Rigid3d.";
    }
};

}
