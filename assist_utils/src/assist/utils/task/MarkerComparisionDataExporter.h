#pragma once

#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/tasks/TaskPolicy.h>
#include <assist/core/type/vector.h>
#include <assist/core/type/FileName.h>
#include <assist/utils/data/Button.h>
#include <assist/core/type/Vec.h>

#include <vector>
#include <fstream>
#include <numeric>
#include <iostream>

namespace assist::utils {

class MarkerComparisionDataExporter : public core::TaskNode {
public:
    core::DataLinkIn<utils::Button> d_button_launch;
    core::DataLinkIn<std::string> d_FilePathMarkersClick;
    core::DataLinkIn<std::string> d_FilePathMarkersProcess;
    core::DataLinkIn<std::string> d_FilePathMarkerErrors;
    core::DataLinkIn<std::vector<Vec2i>> d_MarkersClicked;
    core::DataLinkIn<std::vector<Vec2i>> d_MarkersProcessed;
    core::DataLinkOut<std::vector<std::vector<double>>> d_ErrorByMarkers;
    core::DataLinkOut<double> d_ErrorTotal;

    std::ofstream* outfileMarkersClick;
    std::ofstream* outfileMarkersProcess;
    std::ofstream* outfileMarkerErrors;

    class Task_SaveData : public core::LocalTask<core::TaskInput_OnAnySignal, core::TaskInput_OnTaskValidation> {
    public:
        Task_SaveData(const core::BaseInitTask& init) : LocalTaskType(init) {
            m_owner = dynamic_cast<MarkerComparisionDataExporter*>(init.m_owner);
        }

        void on_signal() override { saveData(); }
        void on_validation(core::TaskEvent_TaskValidation*) override { saveData(); }

    private:
        MarkerComparisionDataExporter* m_owner;

        void saveData() {
            auto& owner = m_owner;

            owner->m_MarkersClicked = owner->d_MarkersClicked.getValue();
            owner->m_MarkersProcessed = owner->d_MarkersProcessed.getValue();

            if(owner->m_MarkersProcessed.empty()) return;

            // Compute distances
            auto& errors = owner->d_ErrorByMarkers.beginEdit();
            errors.clear();
            std::vector<double> line;
            for(size_t i = 0; i < owner->m_MarkersClicked.size(); i++){
                line.push_back(euclideanDistance(owner->m_MarkersClicked[i], owner->m_MarkersProcessed[i]));
            }
            errors.push_back(line);
            owner->d_ErrorByMarkers.endEdit();

            if(owner->m_initialized_Click && owner->m_initialized_Process && owner->m_initialized_Diff){
                reopenFilesIfNeeded(owner);

                (*owner->outfileMarkersClick) << owner->m_MarkersClicked << "\n";
                (*owner->outfileMarkersProcess) << owner->m_MarkersProcessed << "\n";
                (*owner->outfileMarkerErrors) << line << "\n";

                double sum = std::accumulate(line.begin(), line.end(), 0.0);
                owner->d_ErrorTotal.setValue(sum/line.size());

                owner->outfileMarkersClick->close();
                owner->outfileMarkersProcess->close();
                owner->outfileMarkerErrors->close();
            }
        }

        static void reopenFilesIfNeeded(MarkerComparisionDataExporter* owner) {
            if(!owner->outfileMarkersClick->is_open()){
                owner->outfileMarkersClick->open(owner->d_FilePathMarkersClick.getValue(), std::ios_base::app | std::ios_base::ate);
            }
            if(!owner->outfileMarkersProcess->is_open()){
                owner->outfileMarkersProcess->open(owner->d_FilePathMarkersProcess.getValue(), std::ios_base::app | std::ios_base::ate);
            }
            if(!owner->outfileMarkerErrors->is_open()){
                owner->outfileMarkerErrors->open(owner->d_FilePathMarkerErrors.getValue(), std::ios_base::app | std::ios_base::ate);
            }
        }

        static double euclideanDistance(const Vec2i& p1, const Vec2i& p2) {
            int dx = p2[0] - p1[0];
            int dy = p2[1] - p1[1];
            return std::sqrt(dx*dx + dy*dy);
        }
    };

    Task_SaveData m_task;

    MarkerComparisionDataExporter()
    : d_button_launch(initLink(&d_button_launch, "d_button_launch", "Launch Button"))
    , d_FilePathMarkersClick(initLink(&d_FilePathMarkersClick, "d_FilePathMarkersClick", "Click markers file path"))
    , d_FilePathMarkersProcess(initLink(&d_FilePathMarkersProcess, "d_FilePathMarkersProcess", "Processed markers file path"))
    , d_FilePathMarkerErrors(initLink(&d_FilePathMarkerErrors, "d_FilePathMarkerErrors", "Marker errors file path"))
    , d_MarkersClicked(initLink(&d_MarkersClicked, "d_MarkersClicked", "Clicked markers"))
    , d_MarkersProcessed(initLink(&d_MarkersProcessed, "d_MarkersProcessed", "Processed markers"))
    , d_ErrorByMarkers(initLink(&d_ErrorByMarkers, "d_ErrorByMarkers", "Per-marker errors"))
    , d_ErrorTotal(initLink(&d_ErrorTotal, "d_ErrorTotal", "Average error"))
    , m_task(_init("save", "Export marker comparison data when triggered"))
    {}

    static const char* description() {
        return "Exports clicked vs processed marker positions and computes per-marker errors.";
    }

private:
    std::vector<Vec2i> m_MarkersClicked;
    std::vector<Vec2i> m_MarkersProcessed;

    core::Filename m_fileNameMarkersClick;
    core::Filename m_fileNameMarkersProcess;
    core::Filename m_fileNameErrorsByMarkers;
    bool m_initialized_Click = false;
    bool m_initialized_Process = false;
    bool m_initialized_Diff = false;
};

}
