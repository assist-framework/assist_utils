#pragma once

#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/type/vector.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/type/FileName.h>

#include <vector>
#include <fstream>
#include <numeric>
#include <iostream>

namespace assist::utils {

class DataExporter : public core::TaskNode {
public:
    core::DataLinkIn<std::string> d_FilePath;
    core::DataLinkIn<std::string> d_FilePathAngular;
    core::DataLinkIn<std::string> d_FilePathStress;
    core::DataLinkIn<std::string> d_FilePathMarkersDiff;
    core::DataLinkIn<std::vector<Vec3d>> d_dataBlock1;
    core::DataLinkIn<Vec3d> d_dataBlock2;
    core::DataLinkIn<bool> d_startSaveValue;
    core::DataLinkIn<bool> d_endReached;
    core::DataLinkIn<Vec3d> d_tangeant;
    core::DataLinkIn<std::vector<Rigid3d>> d_needle;
    core::DataLinkIn<std::vector<double>> d_dQ;
    core::DataLinkIn<std::vector<double>> d_stress;
    core::DataLinkIn<double> d_markersDiff;

    std::ofstream* outfile = nullptr;
    std::ofstream* outfileAngular = nullptr;
    std::ofstream* outfileStress = nullptr;
    std::ofstream* outfileMarkersDiff = nullptr;

    class Task_SaveData
            : public core::LocalTask<DataExporter>
            , public core::TaskRequirement<>
            , public core::TaskInput<core::TaskInput_OnAnySignal, core::TaskInput_OnTaskValidation> {
    public:
        Task_SaveData(const core::BaseInitTask& init) : LocalTaskType(init) {}

        void on_any_signal() override {
            saveData();
        }

        void on_validation(core::TaskEvent_TaskValidation* ev) override {
            saveData();
        }

    private:
        void saveData() {
            auto& owner = m_owner;

            owner->m_dataBlock1 = owner->d_dataBlock1.getValue();
            owner->m_dataBlock2 = owner->d_dataBlock2.getValue();
            owner->m_needle = owner->d_needle.getValue();
            owner->m_stress = owner->d_stress.getValue();

            if(owner->m_initialized && owner->d_startSaveValue.getValue() && !owner->d_endReached.getValue()) {
                double error = (owner->m_dataBlock1[0] - owner->m_dataBlock2).norm();
                owner->tipError.push_back(error);
                Vec3d needleOri = (owner->m_needle.at(1).getCenter() - owner->m_needle.at(0).getCenter()).normalized();
                double angle = acos(dot(needleOri, owner->d_tangeant.getValue()));
                owner->angleError.push_back(angle);
                double stress = std::accumulate(owner->m_stress.begin(), owner->m_stress.end(), 0.0) / owner->m_stress.size();
                owner->m_stressAvg.push_back(stress);
                Vec4d tuple = Vec4d(error, angle, stress, 0.0);
                owner->m_OutError.push_back(tuple);
                owner->m_markersDiff.push_back(owner->d_markersDiff.getValue());
            }
            else if(owner->m_initialized && owner->d_startSaveValue.getValue() && owner->d_endReached.getValue() && !owner->m_flushed) {
                Vec6d dQVec(owner->d_dQ.getValue()[0], owner->d_dQ.getValue()[1], owner->d_dQ.getValue()[2],
                            owner->d_dQ.getValue()[3], owner->d_dQ.getValue()[4], owner->d_dQ.getValue()[5]);
                double error = (owner->m_dataBlock1[0] - owner->m_dataBlock2).norm();

                if(dQVec.norm() < 0.0001 && error > owner->m_currentError) {
                    if(!owner->outfile->is_open()) owner->outfile->open(owner->d_FilePath.getValue(), std::ios_base::app | std::ios_base::ate);
                    if(!owner->outfileAngular->is_open()) owner->outfileAngular->open(owner->d_FilePathAngular.getValue(), std::ios_base::app | std::ios_base::ate);
                    if(!owner->outfileStress->is_open()) owner->outfileStress->open(owner->d_FilePathStress.getValue(), std::ios_base::app | std::ios_base::ate);
                    if(!owner->outfileMarkersDiff->is_open()) owner->outfileMarkersDiff->open(owner->d_FilePathMarkersDiff.getValue(), std::ios_base::app | std::ios_base::ate);

                    (*owner->outfile) << owner->tipError << "\n";
                    (*owner->outfileAngular) << owner->angleError << "\n";
                    (*owner->outfileStress) << owner->m_stressAvg << "\n";
                    (*owner->outfileMarkersDiff) << owner->m_markersDiff << "\n";

                    owner->m_flushed = true;

                    owner->outfile->close();
                    owner->outfileAngular->close();
                    owner->outfileStress->close();
                    owner->outfileMarkersDiff->close();
                }
                else {
                    owner->m_currentError = error;
                }
            }
        }
    };

    Task_SaveData m_task;

    DataExporter()
    : d_FilePath(initLink(&d_FilePath, "filePath", "File Path for position data"))
    , d_FilePathAngular(initLink(&d_FilePathAngular, "filePathAngle", "File Path for angular data"))
    , d_FilePathStress(initLink(&d_FilePathStress, "filePathStress", "File Path for stress data"))
    , d_FilePathMarkersDiff(initLink(&d_FilePathMarkersDiff, "filePathMarkersDiff", "File Path for markers difference"))
    , d_dataBlock1(initLink(&d_dataBlock1, "tipPos", "Block Data to save"))
    , d_dataBlock2(initLink(&d_dataBlock2, "ciblePos", "Target Position"))
    , d_startSaveValue(initLink(&d_startSaveValue, "saveValue", "Start saving data"))
    , d_endReached(initLink(&d_endReached, "endReached", "End of data reached"))
    , d_tangeant(initLink(&d_tangeant, "tangeant", "Tangent vector"))
    , d_needle(initLink(&d_needle, "needle", "Needle Rigid3d data"))
    , d_dQ(initLink(&d_dQ, "dQ", "dq vector"))
    , d_stress(initLink(&d_stress, "stress", "Stress values"))
    , d_markersDiff(initLink(&d_markersDiff, "markersDiff", "Markers differences"))
    , m_task(_init("save", "Export data to files when triggered"))
    {}

    const char * getHelp() const override {
        return "DataExporter: exports position, angular, stress, and marker difference data to files when triggered.";
    }

private:
    std::vector<Vec3d> m_dataBlock1;
    Vec3d m_dataBlock2;
    std::vector<Rigid3d> m_needle;
    double angle;
    core::Filename m_fileName;
    core::Filename m_fileNameAngular;
    core::Filename m_fileNameStress;
    core::Filename m_fileNameMarkersDiff;
    bool m_initialized = false;
    std::vector<double> tipError;
    std::vector<double> angleError;
    Vec6d dQ;
    bool m_flushed = false;
    std::vector<double> m_stress;
    std::vector<double> m_stressAvg;
    std::vector<Vec4d> m_OutError;
    std::vector<double> m_markersDiff;
    double m_currentError;
};

}
