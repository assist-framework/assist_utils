#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>
#include <algorithm>
#include <numeric>
namespace assist::utils {

bool compareVec2(const Vec2i& a, const Vec2i& b) {
    if (a[0] == b[0]) {
        return a[1] < b[1];
    }
    return a[0] < b[0];
}

class MarkersSorting : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec2i>> d_markersIn_Index;
    core::DataLinkIn<std::vector<Vec2i>> d_markersIn_ToSort;
    core::DataLinkOut<std::vector<Vec2i>> d_markersOut_Sorted;



    MarkersSorting()
        : d_markersIn_Index(initLink(&d_markersIn_Index, "d_markersIn_Index", "Input Markers"))
        , d_markersIn_ToSort(initLink(&d_markersIn_ToSort, "d_markersIn_ToSort", "Input Markers"))
        , d_markersOut_Sorted(initLink(&d_markersOut_Sorted, "d_markersOut_Sorted", "Output Markers"))

    {
        installTask("Sort", std::bind(&MarkersSorting::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_markersIn_Index,&d_markersIn_ToSort,&d_markersOut_Sorted}))
                .addInputs(core::TaskInput_OnModification::create({&d_markersIn_ToSort}))
                .addInputs(core::TaskInput_OnTaskValidation::create());

    }



    virtual void execute(core::TaskEvent* ) {
        auto  & sorted = d_markersOut_Sorted.beginEdit();
        std::vector<Vec2i> m_out = sortSecondByFirst(d_markersIn_Index.getValue(),d_markersIn_ToSort.getValue());
        sorted = m_out;
        d_markersOut_Sorted.endEdit();

    }


    std::vector<Vec2i> sortSecondByFirst(const std::vector<Vec2i>& vec1, const std::vector<Vec2i>& vec2) {
        std::vector<size_t> indices(vec1.size());
        std::iota(indices.begin(), indices.end(), 0);  // Initialize indices

        // Sort indices based on the values in vec1
        std::sort(indices.begin(), indices.end(),
                  [&](size_t i, size_t j) {
                      return vec1[i] < vec1[j];
                  });

        // Create a new vector for the sorted elements
        std::vector<Vec2i> sortedVec2(vec2.size());
        for (size_t i = 0; i < indices.size(); ++i) {
            sortedVec2[i] = vec2[indices[i]];
        }
        return sortedVec2;
    }



};



}
