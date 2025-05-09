#pragma once

#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/TaskPolicy.h>
//#include <assist/assist_ml/exporter/MLBlockDataSave.h>
#include <assist/core/type/vector.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/type/FileName.h>
#include <assist/utils/data/Button.h>

#include <vector>
#include <stdio.h>
#include <boost/asio.hpp>
#include <sys/socket.h>
#include <fstream>
#include <ctime>
#include <chrono>
#include <numeric>

using std::begin, std::end;

namespace assist::utils {

class MarkerComparisionDataExporter : public core::TaskNode {
public:
    //    Params<assist::core::Filename> d_FilePath;
    //    Params<assist::core::Filename> d_FilePathMarkersProcess;
    //    SignalIn<TaskEvent_Any> d_scheduler;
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

    MarkerComparisionDataExporter()
        : d_button_launch(initLink(&d_button_launch,"d_button_launch","scheduler"))
        , d_FilePathMarkersClick(initLink( &d_FilePathMarkersClick, "d_FilePathMarkersClick", "File Path"))
        , d_FilePathMarkersProcess(initLink( &d_FilePathMarkersProcess, "d_FilePathMarkersProcess", "File Path"))
        , d_FilePathMarkerErrors(initLink( &d_FilePathMarkerErrors, "d_FilePathMarkerErrors", "File Path"))
        , d_ErrorByMarkers(initLink(&d_ErrorByMarkers, "d_ErrorByMarkers", "Block Data To Save"))
        , d_MarkersClicked(initLink(&d_MarkersClicked, "d_MarkersClicked", "Block Data To Save"))
        , d_MarkersProcessed(initLink(&d_MarkersProcessed, "d_MarkersProcessed", "Block Data To Save"))
        , d_ErrorTotal(initLink(&d_ErrorTotal, "d_ErrorTotal", "Block Data To Save"))

        //        , d_OutAngleError(initLink(&d_OutAngleError, "outAngleError", "angle error out"))
        //        , d_OutStressAverage(initLink(&d_OutStressAverage, "outStressAverage", "stress out"))
    {
        installTask("save",std::bind(&MarkerComparisionDataExporter::saveDataToFile,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_FilePathMarkersClick, &d_FilePathMarkersProcess, &d_FilePathMarkerErrors,
                                                                          &d_ErrorByMarkers,&d_ErrorTotal,
                                                                          &d_MarkersClicked,&d_MarkersProcessed}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_button_launch}))
                .addInputs(core::TaskInput_OnTaskValidation::create());



    }

    virtual void init() override {
        std::cout <<"INIT " << std::endl;
        std::cout << "Connect?:" <<  d_FilePathMarkersProcess.isConnected() << std::endl;
        std::cout << "file?:" <<   d_FilePathMarkersProcess.getValue().length() << std::endl;
        if (d_FilePathMarkersClick.isConnected() && d_FilePathMarkersClick.getValue().length() != 0){

            m_fileNameMarkersClick.setPath(d_FilePathMarkersClick.getValue());

            const std::string& filename = m_fileNameMarkersClick.getFullPath();
            //            std::cout << "filename:" <<  filename << std::endl;
            if (!filename.empty())
            {
                outfileMarkersClick = new std::ofstream(filename.c_str(),  std::ios_base::out | std::ios_base::app | std::ios_base::ate);

                //                std::cout << "CREATED" << std::endl;
                if( !outfileMarkersClick->is_open() )
                {
                    std::cout<< "Error creating file "<< m_fileNameMarkersClick.getPath();
                    delete outfileMarkersClick;
                    outfileMarkersClick = NULL;
                }
                else{
                    std::cout << "m_fileNameMarkersClick initialized" << std::endl;
                    m_initialized_Click = true;
                }
            }
        }

        if (d_FilePathMarkersProcess.isConnected() && d_FilePathMarkersProcess.getValue().length() != 0){

            m_fileNameMarkersProcess.setPath(d_FilePathMarkersProcess.getValue());
            const std::string& filename = m_fileNameMarkersProcess.getFullPath();
            //            std::cout<< "file "<< filename << std::endl;
            if (!filename.empty())
            {
                outfileMarkersProcess= new std::ofstream(filename.c_str(), std::ios_base::app | std::ios_base::ate);

                if( !outfileMarkersProcess->is_open() )
                {
                    std::cout<< "Error creating file "<< m_fileNameMarkersProcess.getPath();
                    delete outfileMarkersProcess;
                    outfileMarkersProcess = NULL;

                }
                else{
                    m_initialized_Process = true;
                    std::cout << "m_fileNameMarkersProcess initialized" << std::endl;
                }
            }
        }

        if (d_FilePathMarkerErrors.isConnected() && d_FilePathMarkerErrors.getValue().size() !=0){

            m_fileNameErrorsByMarkers.setPath(d_FilePathMarkerErrors.getValue());
            const std::string& filename = m_fileNameErrorsByMarkers.getFullPath();
            //        std::cout<< "file Angular"<< filenameAngular << std::endl;
            if (!filename.empty())
            {
                outfileMarkerErrors = new std::ofstream(filename.c_str(), std::ios_base::app | std::ios_base::ate);

                if( !outfileMarkerErrors->is_open() )
                {
                    std::cout<< "Error creating file "<< m_fileNameErrorsByMarkers.getPath();
                    delete outfileMarkerErrors;
                    outfileMarkerErrors = NULL;

                }
                else{
                    m_initialized_Diff = true;
                    std::cout << "m_fileNameErrorsByMarkers initialized" << std::endl;
                }
            }
        }

    }

    double euclideanDistance(const Vec2u& p1, const Vec2u& p2) {
        int dx = p2[0] - p1[0];
        int dy = p2[1] - p1[1];
        return sqrt(dx * dx + dy * dy);
    }


    virtual void saveDataToFile(core::TaskEvent*){

        m_MarkersClicked = d_MarkersClicked.getValue();
        m_MarkersProcessed = d_MarkersProcessed.getValue();
//        std::vector<int> fuckingOutput;
//        for (size_t i = 0; i < m_MarkersProcessed.size(); i++){
//            fuckingOutput.push_back(m_MarkersProcessed[i][0]);
//            fuckingOutput.push_back(m_MarkersProcessed[i][1]);
//        }

        if (!m_MarkersProcessed.empty()){
            std::cout << "Processed markers size: " << m_MarkersProcessed.size() << std::endl;

            auto & errors = d_ErrorByMarkers.beginEdit();
            errors.clear();
            std::vector<double> line;
            for( size_t i = 0; i < m_MarkersClicked.size(); i++){
                line.push_back(euclideanDistance(m_MarkersClicked[i],m_MarkersProcessed[i]));
            }
            errors.push_back(line);
            d_ErrorByMarkers.endEdit();

            if (m_initialized_Click && m_initialized_Process && m_initialized_Diff){

                if(!outfileMarkersClick->is_open()){
                    m_fileNameMarkersClick = d_FilePathMarkersClick.getValue();
                    const std::string& filename = m_fileNameMarkersClick.getFullPath();
                    outfileMarkersClick->open(filename.c_str(), std::ios_base::app | std::ios_base::ate);
                    std::cout <<"Reopen 1: " << filename << std::endl;
                }

                if(!outfileMarkersProcess->is_open()){
                    m_fileNameMarkersProcess = d_FilePathMarkersProcess.getValue();
                    const std::string& filename = m_fileNameMarkersProcess.getFullPath();
                    outfileMarkersProcess->open(filename.c_str(), std::ios_base::app | std::ios_base::ate);
                    std::cout <<"Reopen 2: " << filename << std::endl;
                }

                if(!outfileMarkerErrors->is_open()){
                    m_fileNameErrorsByMarkers = d_FilePathMarkerErrors.getValue();
                    const std::string& filename2 = m_fileNameErrorsByMarkers.getFullPath();
                    outfileMarkerErrors->open(filename2.c_str(), std::ios_base::app | std::ios_base::ate);
                    std::cout <<"Reopen 3: " << filename2 << std::endl;
                }

                (*outfileMarkersClick) << m_MarkersClicked << "\n";
//                std::cout << "Before catastropic: " << fuckingOutput << std::endl;

                (*outfileMarkersProcess) << m_MarkersProcessed << "\n";
                (*outfileMarkerErrors) << line << "\n";

                double sum = accumulate(line.begin(), line.end(), 0);
                d_ErrorTotal.setValue(sum/line.size());

                outfileMarkersClick->close();
                outfileMarkersProcess->close();
                outfileMarkerErrors->close();
            }
        }
    }

private:

    std::vector<Vec2i>   m_MarkersClicked;
    std::vector<Vec2i>   m_MarkersProcessed;
    std::vector<Rigid3d> m_needle;
    double               angle;
    core::Filename       m_fileNameErrorsByMarkers;
    core::Filename       m_fileNameMarkersClick;
    core::Filename       m_fileNameMarkersProcess;
    bool                 m_initialized_Click = false;
    bool                 m_initialized_Process = false;
    bool                 m_initialized_Diff = false;

    std::vector<double>  tipError;
    std::vector<double>  angleError;
    Vec6d                dQ;
    bool                 m_flushed = false;
    std::vector<double>  m_stress;
    std::vector<double>  m_stressAvg;
    std::vector<Vec4d>   m_OutError;
};

}
