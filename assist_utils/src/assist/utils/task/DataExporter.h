#pragma once

#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/type/vector.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/type/FileName.h>

#include <vector>
#include <fstream>
#include <numeric>
#include <iostream>
#include <cmath>

namespace assist::utils {

class DataExporter : public core::SimpleTaskNode,
                     public core::TaskRequirement<core::TaskRequirement_Connected>,
                     public core::TaskInput<core::TaskInput_OnAnySignal, core::TaskInput_OnTaskValidation>
{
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

    DataExporter()
        : TaskInput_OnAnySignal("signal")
        , d_FilePath(_init("filePath", "File path for position data"))
        , d_FilePathAngular(_init("filePathAngle", "File path for angular data"))
        , d_FilePathStress(_init("filePathStress", "File path for stress data"))
        , d_FilePathMarkersDiff(_init("filePathMarkersDiff", "File path for markers difference"))
        , d_dataBlock1(_init("tipPos", "Block data to save"))
        , d_dataBlock2(_init("ciblePos", "Target position"))
        , d_startSaveValue(_init("saveValue", "Start saving data"))
        , d_endReached(_init("endReached", "End of data reached"))
        , d_tangeant(_init("tangeant", "Tangent vector"))
        , d_needle(_init("needle", "Needle Rigid3d data"))
        , d_dQ(_init("dQ", "dq vector"))
        , d_stress(_init("stress", "Stress values"))
        , d_markersDiff(_init("markersDiff", "Markers differences"))
    {
        addRequirementsConnected({&d_FilePath, &d_FilePathAngular,&d_dataBlock1,&d_dataBlock2,&d_tangeant,&d_needle});
        setAnySignalName("scheduler");
    }

protected:
    // Remplace on_any_signal() du LocalTask
    void on_any_signal() override {
        saveData();
    }

    // Remplace on_validation() du LocalTask
    void on_validation(core::TaskEvent_TaskValidation* /*ev*/) override {
        saveData();
    }

private:
    void saveData() {
        // mettre à jour les caches locaux depuis les DataLinks
        m_dataBlock1 = d_dataBlock1.getValue();
        m_dataBlock2 = d_dataBlock2.getValue();
        m_needle = d_needle.getValue();
        m_stress = d_stress.getValue();

        if (m_initialized && d_startSaveValue.getValue() && !d_endReached.getValue()) {
            double error = (m_dataBlock1[0] - m_dataBlock2).norm();
            tipError.push_back(error);

            Vec3d needleOri = (m_needle.at(1).getCenter() - m_needle.at(0).getCenter()).normalized();
            double angleVal = std::acos(dot(needleOri, d_tangeant.getValue()));
            angleError.push_back(angleVal);

            double stressAvg = 0.0;
            if (!m_stress.empty()) {
                stressAvg = std::accumulate(m_stress.begin(), m_stress.end(), 0.0) / m_stress.size();
            }
            m_stressAvg.push_back(stressAvg);

            Vec4d tuple = Vec4d(error, angleVal, stressAvg, 0.0);
            m_OutError.push_back(tuple);

            m_markersDiff.push_back(d_markersDiff.getValue());
        }
        else if (m_initialized && d_startSaveValue.getValue() && d_endReached.getValue() && !m_flushed) {
            const auto dQvec = d_dQ.getValue();
            Vec6d dQVec(
                dQvec.size() > 0 ? dQvec[0] : 0.0,
                dQvec.size() > 1 ? dQvec[1] : 0.0,
                dQvec.size() > 2 ? dQvec[2] : 0.0,
                dQvec.size() > 3 ? dQvec[3] : 0.0,
                dQvec.size() > 4 ? dQvec[4] : 0.0,
                dQvec.size() > 5 ? dQvec[5] : 0.0
            );

            double error = (m_dataBlock1[0] - m_dataBlock2).norm();

            if (dQVec.norm() < 0.0001 && error > m_currentError) {
                if (!outfile->is_open()) {
                    outfile->open(d_FilePath.getValue(), std::ios_base::app | std::ios_base::ate);
                }
                if (!outfileAngular->is_open()) {
                    outfileAngular->open(d_FilePathAngular.getValue(), std::ios_base::app | std::ios_base::ate);
                }
                if (!outfileStress->is_open()) {
                    outfileStress->open(d_FilePathStress.getValue(), std::ios_base::app | std::ios_base::ate);
                }
                if (!outfileMarkersDiff->is_open()) {
                    outfileMarkersDiff->open(d_FilePathMarkersDiff.getValue(), std::ios_base::app | std::ios_base::ate);
                }

                (*outfile) << tipError << "\n";
                (*outfileAngular) << angleError << "\n";
                (*outfileStress) << m_stressAvg << "\n";
                (*outfileMarkersDiff) << m_markersDiff << "\n";

                m_flushed = true;

                outfile->close();
                outfileAngular->close();
                outfileStress->close();
                outfileMarkersDiff->close();
            }
            else {
                m_currentError = error;
            }
        }
    }

private:
    // caches / données internes
    std::vector<Vec3d> m_dataBlock1;
    Vec3d m_dataBlock2;
    std::vector<Rigid3d> m_needle;
    double angle = 0.0;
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
    double m_currentError = 0.0;
};

} // namespace assist::utils
