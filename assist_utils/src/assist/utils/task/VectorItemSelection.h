#pragma once
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/model/BaseLinks.h>
#include <vector>

namespace assist::utils {

template<class T>
class VectorItemSelection : public core::TaskNode {
public:

    Params<unsigned> p_id;
    core::DataLinkIn<std::vector<T>> d_inVec;
    core::DataLinkOut<T> d_outElem;
    core::DataLinkOut<std::vector<T>> d_outElemVec;

    // --- Internal task for single element selection ---
    class Task_SelectElem
            : public core::LocalTask<VectorItemSelection<T>>
            , public core::TaskRequirement<core::TaskRequirement_Connected>
            , public core::TaskInput<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_SelectElem(const core::BaseInitTask& init)
        : core::LocalTask<VectorItemSelection<T>>(init) {}

        void on_modification(core::TaskEvent_Modification* ) override {
            if (this->owner()->d_inVec.getValue().size() > this->owner()->p_id.getValue()) {
                this->owner()->d_outElem.setValue(this->owner()->d_inVec.getValue()[this->owner()->p_id.getValue()]);
            }
        }

        void on_validation(core::TaskEvent_TaskValidation* ev) override {
            on_modification(nullptr);
        }
    };

    // --- Internal task for vector selection ---
    class Task_SelectVec
            : public core::LocalTask<VectorItemSelection<T>>
            , public core::TaskRequirement<core::TaskRequirement_Connected>
            , public core::TaskInput<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_SelectVec(const core::BaseInitTask& init)
        : core::LocalTask<VectorItemSelection<T>>(init) {}

        void on_modification(core::TaskEvent_Modification* ) override {
            if (this->owner()->d_inVec.getValue().size() > this->owner()->p_id.getValue()) {
                std::vector<T> outVec;
                outVec.push_back(this->owner()->d_inVec.getValue()[this->owner()->p_id.getValue()]);
                this->owner()->d_outElemVec.setValue(outVec);
            }
        }

        void on_validation(core::TaskEvent_TaskValidation* ev) override {
            on_modification(nullptr);
        }
    };

    Task_SelectElem m_task_select;
    Task_SelectVec m_task_selectVec;

    VectorItemSelection()
    : p_id(initParams(&p_id, (unsigned)0, "elemId", "Index of element to select"))
    , d_inVec(initLink(&d_inVec, "inVec", "Input vector of elements"))
    , d_outElem(initLink(&d_outElem, "outElem", "Selected element from vector"))
    , d_outElemVec(initLink(&d_outElemVec, "outElemVec", "Vector containing selected element"))
    , m_task_select(_init("select", "Select a single element from input vector"))
    , m_task_selectVec(_init("selectVec", "Select a single element as a vector from input vector"))
    {
        // Connect requirements
        m_task_select.addRequirementsConnected({&d_inVec,&d_outElem});
        m_task_selectVec.addRequirementsConnected({&d_inVec,&d_outElemVec});
    }

    const char * getHelp() const override {
        return "VectorItemSelection: selects a single element or a single-element vector from an input vector based on the specified index.";
    }
};

}
