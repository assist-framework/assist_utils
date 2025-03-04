#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::utils {

class MeshDifferences : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_mesh1;
    core::DataLinkIn<std::vector<Vec3d>> d_mesh2;
    core::DataLinkIn<Vec3d> d_cible;
    core::DataLinkOut<double> d_averageDifferences;
    core::DataLinkOut<double> d_ErrorTipCible;
    core::DataLinkOut<unsigned> d_vecSize;

    MeshDifferences()
        : d_mesh1(initLink(&d_mesh1, "mesh1", "Mesh 1"))
        , d_mesh2(initLink(&d_mesh2, "mesh2", "mesh 2"))
        , d_cible(initLink(&d_cible, "cible", "mesh 2"))
        , d_averageDifferences(initLink(&d_averageDifferences, "avgdiff", "Differences"))
        , d_ErrorTipCible(initLink(&d_ErrorTipCible, "errorTipCible", "Differences"))
        , d_vecSize(initLink(&d_vecSize,  "size", "size"))
    {
        installTask("Compute", std::bind(&MeshDifferences::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_mesh1,&d_mesh2,&d_averageDifferences}))
                .addInputs(core::TaskInput_OnModification::create({&d_mesh1,&d_mesh2}))
                .addInputs(core::TaskInput_OnTaskValidation::create());

        installTask("Compute2", std::bind(&MeshDifferences::computeVecAndSingle,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_mesh1,&d_cible,&d_ErrorTipCible}))
                .addInputs(core::TaskInput_OnModification::create({&d_mesh1,&d_cible}))
                .addInputs(core::TaskInput_OnTaskValidation::create());

    }

    virtual void execute(core::TaskEvent* ) {
        double diff = 0;
        int size = d_mesh1.getValue().size();
        int size2 = d_mesh2.getValue().size();

        if (size == size2 && size > 0){
            for (int i = 0; i < size; i++)
                diff += ((d_mesh1.getValue().at(i) - d_mesh2.getValue().at(i)).norm());

            d_averageDifferences.setValue(diff/size);

            if (d_vecSize.isConnected() && size > 0)
                d_vecSize.setValue(size);
        }
    }

    virtual void computeVecAndSingle(core::TaskEvent* ) {
        double diff = 0;
        diff = ((d_mesh1.getValue().at(0) - d_cible .getValue()).norm());
        d_ErrorTipCible.setValue(diff);
    }


};

}
