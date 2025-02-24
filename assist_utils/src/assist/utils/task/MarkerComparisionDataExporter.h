#pragma once

#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/TaskPolicy.h>
//#include <assist/assist_ml/exporter/MLBlockDataSave.h>
#include <assist/core/type/vector.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/type/FileName.h>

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
    core::DataLinkIn<std::string> d_FilePathMarkersClick;
    core::DataLinkIn<std::string> d_FilePathMarkersProcess;
    core::DataLinkIn<std::string> d_FilePathMarkerErrors;
    core::DataLinkIn<std::vector<Vec2i>> d_MarkersClicked;
    core::DataLinkIn<std::vector<Vec2i>> d_MarkersProcessed;
    core::DataLinkOut<std::vector<std::vector<double>>> d_ErrorByMarkers;
    core::DataLinkOut<std::vector<double>> d_ErrorTotal;

    std::ofstream* outfileMarkersClick;
    std::ofstream* outfileMarkersProcess;
    std::ofstream* outfileMarkerErrors;

    MarkerComparisionDataExporter()
    //        : d_scheduler(initSignal(&d_scheduler,"scheduler","scheduler"))
        : d_FilePathMarkersClick(initLink( &d_FilePathMarkersClick, "d_FilePathMarkersClick", "File Path"))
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
                .addInputs(core::TaskInput_OnModification::create({&d_FilePathMarkersProcess}))
                .addInputs(core::TaskInput_OnTaskValidation::create());
        init();


    }

    virtual void init() override {
        std::cout <<"INIT " << std::endl;

        if (d_FilePathMarkersClick.isConnected() && d_FilePathMarkersClick.getValue().length() != 0){

            m_fileNameMarkersClick.setPath(d_FilePathMarkersClick.getValue());

            const std::string& filename = m_fileNameMarkersClick.getFullPath();

            if (!filename.empty())
            {
                outfileMarkersClick = new std::ofstream(filename.c_str(),  std::ios_base::out | std::ios_base::app | std::ios_base::ate);

                if( !outfileMarkersClick->is_open() )
                {
                    std::cout<< "Error creating file "<< m_fileNameMarkersClick.getPath();
                    delete outfileMarkersClick;
                    outfileMarkersClick = NULL;
                }
                else{
                    m_initialized = true;
                }
            }
        }

        if (d_FilePathMarkersProcess.isConnected() && d_FilePathMarkersProcess.getValue().length() != 0){

            m_fileNameMarkersProcess.setPath(d_FilePathMarkersProcess.getValue());
            const std::string& filename = m_fileNameMarkersProcess.getFullPath();
            std::cout<< "file Angular"<< filename << std::endl;
            if (!filename.empty())
            {
                outfileMarkerErrors = new std::ofstream(filename.c_str(), std::ios_base::app | std::ios_base::ate);

                if( !outfileMarkerErrors->is_open() )
                {
                    std::cout<< "Error creating file "<< m_fileNameMarkersProcess.getPath();
                    delete outfileMarkerErrors;
                    outfileMarkerErrors = NULL;
                }
                else{
                    m_initialized = true;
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
                    m_initialized = true;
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

        auto & errors = d_ErrorByMarkers.beginEdit();
        std::vector<double> line;
        for( size_t i = 0; i < m_MarkersClicked.size(); i++){
            line.push_back(euclideanDistance(m_MarkersClicked[i],m_MarkersProcessed[i]));
        }
        errors.push_back(line);
        d_ErrorByMarkers.endEdit();

        std::cout <<"Flush m_MarkersClicked to file" << std::endl;
        if(!outfileMarkersClick->is_open()){
            m_fileNameMarkersClick = d_FilePathMarkersClick.getValue();
            const std::string& filename = m_fileNameMarkersClick.getFullPath();
            outfileMarkersClick->open(filename.c_str(), std::ios_base::app | std::ios_base::ate);
            (*outfileMarkersClick) << m_MarkersClicked << "\n";
        }

        std::cout <<"Flush m_MarkersProcess to file" << std::endl;
        if(!outfileMarkersProcess->is_open()){
            m_fileNameMarkersProcess = d_FilePathMarkersProcess.getValue();
            const std::string& filename = m_fileNameMarkersProcess.getFullPath();
            outfileMarkersProcess->open(filename.c_str(), std::ios_base::app | std::ios_base::ate);
            (*outfileMarkersProcess) << m_MarkersProcessed << "\n";
        }


        std::cout <<"Flush m_MarkersErrorto file" << std::endl;
        if(!outfileMarkerErrors->is_open()){
            m_fileNameErrorsByMarkers = d_FilePathMarkerErrors.getValue();
            const std::string& filename = m_fileNameErrorsByMarkers.getFullPath();
            outfileMarkerErrors->open(filename.c_str(), std::ios_base::app | std::ios_base::ate);
            (*outfileMarkerErrors) << line << "\n";
        }


        //                // std::cout << "m_initialized:" << m_initialized << std::endl;
        //                // std::cout << "d_startSaveValue:" << d_startSaveValue.getValue() << std::endl;
        //                // std::cout << "d_endReached:" << d_endReached.getValue() << std::endl;
        //                if(m_initialized && d_startSaveValue.getValue() && !d_endReached.getValue()){
        //                     std::cout << "Recording data" << std::endl;
        //                    double error = (m_dataBlock1[0]-m_dataBlock2).norm();
        //                    tipError.push_back(error);
        //                    Vec3d needleOri = (m_needle.at(1).getCenter() - m_needle.at(0).getCenter()).normalized();
        //                    double angle = acos(dot(needleOri,d_tangeant.getValue()));
        //                    angleError.push_back(angle);
        //                    double stress = std::accumulate(m_stress.begin(),m_stress.end(),0.0) / m_stress.size();
        //                    m_stressAvg.push_back(stress);
        //                    Vec4d tuple = Vec4d(error,angle,stress,0.0);
        //                    m_OutError.push_back(tuple);
        //                    d_OutError.setValue(m_OutError);
        //                }
        //                else{
        //                    if (m_initialized && d_startSaveValue.getValue() && d_endReached.getValue()){
        //                        std::vector<double> d = d_dQ.getValue();
        //                        dQ = Vec6d(d[0],d[1],d[2],d[3],d[4],d[5]);
        //                        double error = (m_dataBlock1[0]-m_dataBlock2).norm();
        //                        if (!m_flushed && error < dQ.norm() && error < 0.5) {
        //                            std::cout <<"Flush vectors to file" << std::endl;
        //                            if(!outfile->is_open()){
        //                                m_fileName = d_FilePath.getValue();
        //                                const std::string& filename = m_fileName.getFullPath();
        //                                outfile->open(filename.c_str(), std::ios_base::app | std::ios_base::ate);

        //                            }

        //                            if(!outfileMarkerErrors->is_open()){
        //                                m_fileNameMarkersProcess = d_FilePathMarkersProcess.getValue();
        //                                const std::string& filenameAngular = m_fileNameMarkersProcess.getFullPath();
        //                                outfileMarkerErrors->open(filenameAngular.c_str(), std::ios_base::app | std::ios_base::ate);

        //                            }

        //                            if(!outfileMarkerErrors->is_open()){
        //                                m_fileNameErrorsByMarkers = d_FilePathMarkerErrors.getValue();
        //                                const std::string& fileNameErrorByMarkers = m_fileNameErrorsByMarkers.getFullPath();
        //                                outfileMarkerErrors->open(fileNameErrorByMarkers.c_str(), std::ios_base::app | std::ios_base::ate);

        //                            }

        //                            (*outfile) << tipError << "\n";
        //                            (*outfileMarkerErrors) << angleError << "\n";
        //                            (*outfileMarkerErrors) << m_stressAvg << "\n";

        //                            m_flushed = true;
        //                            outfile->close();
        //                            outfileMarkerErrors->close();
        //                            outfileMarkerErrors->close();

        //                        }
        //                    }
        //                    else
        //                        return ;

    }

private:

    std::vector<Vec2i>   m_MarkersClicked;
    std::vector<Vec2i>   m_MarkersProcessed;
    std::vector<Rigid3d> m_needle;
    double               angle;
    core::Filename       m_fileNameErrorsByMarkers;
    core::Filename       m_fileNameMarkersClick;
    core::Filename       m_fileNameMarkersProcess;
    bool                 m_initialized = false;
    std::vector<double>  tipError;
    std::vector<double>  angleError;
    Vec6d                dQ;
    bool                 m_flushed = false;
    std::vector<double>  m_stress;
    std::vector<double>  m_stressAvg;
    std::vector<Vec4d>   m_OutError;
};

}
