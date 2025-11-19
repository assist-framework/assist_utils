#pragma once
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/model/BaseLinks.h>
#include <vector>

namespace assist::utils {

template<class T>
class VectorItemSelection
    : public core::SimpleTaskNode
    , public core::TaskPolicy<core::TaskRequirement_Connected,core::TaskInput_OnModification,core::TaskInput_OnTaskValidation>
{
public:

    Params<unsigned> p_id;
    core::DataLinkIn<std::vector<T>> d_inVec;
    core::DataLinkOut<T> d_outElem;
    core::DataLinkOut<std::vector<T>> d_outElemVec;

    VectorItemSelection()
        : p_id(initParams(&p_id, (unsigned)0, "elemId", "Index of element to select"))
        , d_inVec(initLink(&d_inVec, "inVec", "Input vector of elements"))
        , d_outElem(initLink(&d_outElem, "outElem", "Selected element from vector"))
        , d_outElemVec(initLink(&d_outElemVec, "outElemVec", "Vector containing selected element"))
    {
        // Requirements
        addRequirementsConnected({&d_inVec, &d_outElem, &d_outElemVec});
        // Inputs
        addInputModification({&d_inVec, &p_id});
    }

    // --- Unified callback for selection ---
    void on_modification(core::TaskEvent_Modification*) override {
        const auto& vec = d_inVec.getValue();
        unsigned id = p_id.getValue();

        if (id < vec.size()) {
            // Output single element
            d_outElem.setValue(vec[id]);

            // Output as vector
            std::vector<T> outVec{ vec[id] };
            d_outElemVec.setValue(outVec);
        }
    }

    void on_validation(core::TaskEvent_TaskValidation*) override {
        on_modification(nullptr);
    }
};

}
