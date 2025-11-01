#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/tasks/TaskPolicy.h>
#include <assist/core/type/FileName.h>
#include <assist/core/type/vector.h>

#include <vector>
#include <fstream>
#include <iostream>

namespace assist::utils {

class MeshDifferencesLiver : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_Surface_1;
    core::DataLinkIn<std::vector<Vec3d>> d_Surface_2;
    core::DataLinkIn<std::vector<Vec3d>> d_Liver_1;
    core::DataLinkIn<std::vector<Vec3d>> d_Liver_2;
    core::DataLinkIn<bool> d_MaxInspiration;
    core::DataLinkIn<bool> d_MaxExpiration;
    core::DataLinkOut<double> d_averageSurfaceDifferences;
    core::DataLinkOut<double> d_averageVolumeDifferences;
    core::DataLinkIn<std::string> d_FilePath;

    std::ofstream* outfile = nullptr;

    // =====================================================
    // Task: Compute liver differences
    // =====================================================
    class Task_Compute
        : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_Compute(const core::BaseInitTask& init)
            : LocalTaskType(init) {
            m_owner = dynamic_cast<MeshDifferencesLiver*>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification*) override { execute(); }
        void on_validation(core::TaskEvent_TaskValidation*) override { execute(); }

    private:
        void execute() {
            const auto& surf1 = m_owner->d_Surface_1.getValue();
            const auto& surf2 = m_owner->d_Surface_2.getValue();
            const auto& liver1 = m_owner->d_Liver_1.getValue();
            const auto& liver2 = m_owner->d_Liver_2.getValue();

            double diffS = 0.0;
            double diffV = 0.0;

            int sizeSurface1 = static_cast<int>(surf1.size());
            int sizeSurface2 = static_cast<int>(surf2.size());
            int sizeVolume1  = static_cast<int>(liver1.size());
            int sizeVolume2  = static_cast<int>(liver2.size());

            if (sizeSurface1 == sizeSurface2 && sizeSurface1 > 0) {
                for (int i = 0; i < sizeSurface1; ++i)
                    diffS += (surf1[i] - surf2[i]).norm();
                m_owner->d_averageSurfaceDifferences.setValue(diffS / sizeSurface1);
            }

            if (sizeVolume1 == sizeVolume2 && sizeVolume1 > 0) {
                for (int i = 0; i < sizeVolume1; ++i)
                    diffV += (liver1[i] - liver2[i]).norm();
                m_owner->d_averageVolumeDifferences.setValue(diffV / sizeVolume1);
            }

            if (m_owner->d_MaxInspiration.getValue())
                m_owner->m_beginCycle = true;
            if (m_owner->d_MaxExpiration.getValue())
                m_owner->m_endCycle = true;

            if (m_owner->m_initialized && m_owner->m_beginCycle) {
                if (!m_owner->m_endCycle) {
                    m_owner->m_errorSurface += diffS / sizeSurface1;
                    m_owner->m_errorVolume  += diffV / sizeVolume1;
                    m_owner->m_surfaceError.push_back(diffS / sizeSurface1);
                    m_owner->m_volumeError.push_back(diffV / sizeVolume1);
                } else {
                    // flush to file
                    if (!m_owner->outfile->is_open()) {
                        const std::string& filename = m_owner->m_fileName.getFullPath();
                        m_owner->outfile->open(filename.c_str(), std::ios_base::app | std::ios_base::ate);
                    }
                    (*m_owner->outfile) << m_owner->m_surfaceError << "\n";
                    (*m_owner->outfile) << m_owner->m_volumeError << "\n";
                    m_owner->m_errorSurface = 0.0;
                    m_owner->m_errorVolume = 0.0;
                    m_owner->outfile->close();
                    m_owner->m_initialized = false;
                }
            }
        }

        MeshDifferencesLiver* m_owner = nullptr;
    };

    Task_Compute m_task_compute;

    // =====================================================
    // Constructor
    // =====================================================
    MeshDifferencesLiver()
    : d_Surface_1(initLink(&d_Surface_1, "Surface_1", "Surface 1 points"))
    , d_Surface_2(initLink(&d_Surface_2, "Surface_2", "Surface 2 points"))
    , d_Liver_1(initLink(&d_Liver_1, "Liver_1", "Liver 1 points"))
    , d_Liver_2(initLink(&d_Liver_2, "Liver_2", "Liver 2 points"))
    , d_MaxInspiration(initLink(&d_MaxInspiration, "Inspiration", "Max inspiration flag"))
    , d_MaxExpiration(initLink(&d_MaxExpiration, "Expiration", "Max expiration flag"))
    , d_averageSurfaceDifferences(initLink(&d_averageSurfaceDifferences, "avgdiffSurface", "Average surface difference"))
    , d_averageVolumeDifferences(initLink(&d_averageVolumeDifferences, "avgdiffVolumes", "Average liver volume difference"))
    , d_FilePath(initLink(&d_FilePath, "filePath", "Path to output file"))
    , m_task_compute(_init("Compute", "Compute liver and surface differences"))
    {
        m_task_compute.addRequirements(core::TaskRequirement_Connected::create({
            &d_Surface_1, &d_Surface_2, &d_averageSurfaceDifferences,
            &d_Liver_1, &d_Liver_2, &d_averageVolumeDifferences,
            &d_FilePath, &d_MaxInspiration, &d_MaxExpiration
        }));

        m_task_compute.addInputModification({ &d_Surface_1, &d_Surface_2, &d_Liver_1, &d_Liver_2 });
    }

    // =====================================================
    // Initialization
    // =====================================================
    virtual void init() override {
        if (d_FilePath.isConnected() && !d_FilePath.getValue().empty()) {
            m_fileName.setPath(d_FilePath.getValue());
            const std::string& filename = m_fileName.getFullPath();
            if (!filename.empty()) {
                outfile = new std::ofstream(filename.c_str(), std::ios_base::out | std::ios_base::app | std::ios_base::ate);
                if (!outfile->is_open()) {
                    std::cout << "Error creating file " << m_fileName.getPath() << std::endl;
                    delete outfile;
                    outfile = nullptr;
                } else {
                    m_initialized = true;
                }
            }
        }
    }

    // =====================================================
    // Description
    // =====================================================
    static const char* description() {
        return R"md(
Computes average differences between liver surfaces and volumes for respiratory cycles.
Records results to file when cycles complete.

**Inputs**
- `Surface_1`, `Surface_2`: Surface meshes.
- `Liver_1`, `Liver_2`: Liver volume meshes.
- `Inspiration`, `Expiration`: Flags indicating respiratory cycle.
- `filePath`: Optional path to save results.

**Outputs**
- `avgdiffSurface`: Average surface difference.
- `avgdiffVolumes`: Average volume difference.
)md";
    }

private:
    bool m_initialized = false;
    bool m_beginCycle = false;
    bool m_endCycle = false;
    core::Filename m_fileName;
    double m_errorSurface = 0.0;
    double m_errorVolume  = 0.0;
    std::vector<double> m_surfaceError;
    std::vector<double> m_volumeError;
};

} // namespace assist::utils
