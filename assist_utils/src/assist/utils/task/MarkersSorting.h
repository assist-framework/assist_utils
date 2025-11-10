#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/type/Vec.h>
#include <vector>
#include <algorithm>
#include <numeric>

namespace assist::utils {

bool compareVec2(const Vec2i& a, const Vec2i& b) {
    if (a[0] == b[0]) return a[1] < b[1];
    return a[0] < b[0];
}

class MarkersSorting : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec2i>> d_markersIn_Index;
    core::DataLinkIn<std::vector<Vec2i>> d_markersIn_ToSort;
    core::DataLinkOut<std::vector<Vec2i>> d_markersOut_Sorted;

    class Task_SortMarkers : public core::LocalTask<MarkersSorting>
                           , public core::TaskRequirement<core::TaskRequirement_Connected>
                           , public core::TaskInput<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_SortMarkers(const core::BaseInitTask& init)
        : LocalTaskType(init) {
            m_owner = dynamic_cast<MarkersSorting*>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification*) override {
            auto& sorted = m_owner->d_markersOut_Sorted.beginEdit();
            sorted = sortSecondByFirst(m_owner->d_markersIn_Index.getValue(), m_owner->d_markersIn_ToSort.getValue());
            m_owner->d_markersOut_Sorted.endEdit();
        }

        void on_validation(core::TaskEvent_TaskValidation* ev) override {
            on_modification(nullptr);
        }

    private:
        std::vector<Vec2i> sortSecondByFirst(const std::vector<Vec2i>& vec1, const std::vector<Vec2i>& vec2) {
            std::vector<size_t> indices(vec1.size());
            std::iota(indices.begin(), indices.end(), 0);

            std::sort(indices.begin(), indices.end(),
                      [&](size_t i, size_t j) { return vec1[i] < vec1[j]; });

            std::vector<Vec2i> sortedVec2(vec2.size());
            for (size_t i = 0; i < indices.size(); ++i)
                sortedVec2[i] = vec2[indices[i]];
            return sortedVec2;
        }
    };

    Task_SortMarkers m_task;

    MarkersSorting()
    : d_markersIn_Index(initLink(&d_markersIn_Index, "markersIn_Index", "Input vector containing marker indices"))
    , d_markersIn_ToSort(initLink(&d_markersIn_ToSort, "markersIn_ToSort", "Input vector of markers to sort"))
    , d_markersOut_Sorted(initLink(&d_markersOut_Sorted, "markersOut_Sorted", "Sorted output markers"))
    , m_task(_init("Sort", "Sort markers based on the index vector"))
    {
        m_task.addRequirementsConnected({&d_markersIn_Index, &d_markersIn_ToSort, &d_markersOut_Sorted});
    }

    const char * getHelp() const override {
        return "MarkersSorting: sorts a vector of markers based on the provided index vector.";
    }
};

}
