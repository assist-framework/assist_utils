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
#include <iostream>
#include <cmath>

namespace assist::utils {

class DataExporterDirect : public core::TaskNode {
public:

    core::DataLinkIn<std::string> d_FilePath;
    core::DataLinkIn<std::string> d_FilePathAngular;
    core::DataLinkIn<std::vector<Vec3d>> d_dataBlock1;
    core::DataLinkIn<Vec3d> d_dataBlock2;
    core::DataLinkIn<bool> d_startSaveValue;
    core::DataLinkIn<bool> d_endReached;
    core::DataLinkIn<Vec3d> d_tangeant;
    core::DataLinkIn<std::vector<Rigid3d>> d_needle;

    std::ofstream* outfile = nullptr;
    std::ofstream* outfileAngular = nullptr;

    class Task_SaveData
            : public core::LocalTask<DataExporterDirect>
            , public core::TaskRequirement<core::TaskRequirement_Connected>
            , public core::TaskInput<core::TaskInput_OnAnySignal, core::TaskInput_OnTaskValidation> {
    public:
        Task_SaveData(const core::BaseInitTask& init)
        : LocalTaskType(init)
        {}

        void on_any_signal() override {
            save();
        }

        void on_validation(core::TaskEvent_TaskValidation*) override {
            save();
        }

    private:
        void save() {
            auto& owner = *m_owner;
            owner.m_dataBlock1 = owner.d_dataBlock1.getValue();
            owner.m_dataBlock2 = owner.d_dataBlock2.getValue();
            owner.m_needle = owner.d_needle.getValue();

            if(owner.m_initialized && owner.d_startSaveValue.getValue() && !owner.d_endReached.getValue()){
                double error = (owner.m_dataBlock1[0] - owner.m_dataBlock2).norm();
                owner.tipError.push_back(error);

                Vec3d needleOri = (owner.m_needle.at(1).getCenter() - owner.m_needle.at(0).getCenter()).normalized();
                double angle = acos(dot(needleOri, owner.d_tangeant.getValue()));
                owner.angleError.push_back(angle);
            }
            else if(owner.m_initialized && owner.d_startSaveValue.getValue() && owner.d_endReached.getValue()) {
                double error = (owner.m_dataBlock1[0] - owner.m_dataBlock2).norm();
                if(!owner.m_flushed && error > owner.m_currentError){
                    if(!owner.outfile->is_open()){
                        owner.outfile->open(owner.d_FilePath.getValue(), std::ios_base::app | std::ios_base::ate);
                    }
                    if(!owner.outfileAngular->is_open()){
                        owner.outfileAngular->open(owner.d_FilePathAngular.getValue(), std::ios_base::app | std::ios_base::ate);
                    }

                    (*owner.outfile) << owner.tipError << "\n";
                    (*owner.outfileAngular) << owner.angleError << "\n";

                    owner.m_flushed = true;
                    owner.outfile->close();
                    owner.outfileAngular->close();
                } else {
                    owner.m_currentError = error;
                }
            }
        }
    };

    Task_SaveData m_task;

    DataExporterDirect()
        : d_FilePath(initLink(&d_FilePath, "filePath", "Path for output file"))
        , d_FilePathAngular(initLink(&d_FilePathAngular, "filePathAngle", "Path for angular output file"))
        , d_dataBlock1(initLink(&d_dataBlock1, "tipPos", "3D positions of tip to save"))
        , d_dataBlock2(initLink(&d_dataBlock2, "ciblePos", "Target position for comparison"))
        , d_startSaveValue(initLink(&d_startSaveValue, "saveValue", "Enable saving data"))
        , d_endReached(initLink(&d_endReached, "endReached", "Flag indicating end of recording"))
        , d_tangeant(initLink(&d_tangeant, "tangeant", "Tangent vector for angle computation"))
        , d_needle(initLink(&d_needle, "needle", "Needle rigid transforms"))
        , m_task(_init("save", "Save data and angles to files"))
    {
        m_task.addRequirementsConnected({
            &d_FilePath, &d_FilePathAngular, &d_dataBlock1, &d_dataBlock2, &d_tangeant, &d_needle
        });
    }

    virtual void init() override {
        angle = 0;
        m_flushed = false;
        m_currentError = 999.99;
        m_initialized = false;

        if(d_FilePath.isConnected() && !d_FilePath.getValue().empty()){
            outfile = new std::ofstream(d_FilePath.getValue(), std::ios_base::out | std::ios_base::app | std::ios_base::ate);
            if(!outfile->is_open()){
                std::cout << "Error creating file " << d_FilePath.getValue() << std::endl;
                delete outfile;
                outfile = nullptr;
            } else {
                m_initialized = true;
            }
        }

        if(d_FilePathAngular.isConnected() && !d_FilePathAngular.getValue().empty()){
            outfileAngular = new std::ofstream(d_FilePathAngular.getValue(), std::ios_base::app | std::ios_base::ate);
            if(!outfileAngular->is_open()){
                std::cout << "Error creating file " << d_FilePathAngular.getValue() << std::endl;
                delete outfileAngular;
                outfileAngular = nullptr;
            } else {
                m_initialized = true;
            }
        }
    }

    const char * getHelp() const override {
        return "Exports 3D tip positions, needle orientations, and errors to files when triggered by a scheduler signal.";
    }

private:
    std::vector<Vec3d> m_dataBlock1;
    Vec3d m_dataBlock2;
    std::vector<Rigid3d> m_needle;
    double angle = 0;
    bool m_initialized = false;
    std::vector<double> tipError;
    std::vector<double> angleError;
    bool m_flushed = false;
    double m_currentError = 0;
};

}
