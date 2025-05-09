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

class DataExporter : public core::TaskNode {
public:
//    Params<assist::core::Filename> d_FilePath;
//    Params<assist::core::Filename> d_FilePathAngular;
    SignalIn<TaskEvent_Any> d_scheduler;
    core::DataLinkIn<std::string> d_FilePath;
    core::DataLinkIn<std::string> d_FilePathAngular;
    core::DataLinkIn<std::string> d_FilePathStress;
    core::DataLinkIn<std::string> d_FilePathMarkersDiff;
    core::DataLinkIn<std::vector<Vec3d>> d_dataBlock1;
    core::DataLinkIn<Vec3d>              d_dataBlock2;
    core::DataLinkIn<bool>               d_startSaveValue;
    core::DataLinkIn<bool>               d_endReached;
    core::DataLinkIn<Vec3d>              d_tangeant;
    core::DataLinkIn<std::vector<Rigid3d>> d_needle;
    core::DataLinkIn<std::vector<double>>  d_dQ;
    core::DataLinkIn<std::vector<double>>  d_stress;
    core::DataLinkIn<double>               d_markersDiff;
//    core::DataLinkOut<std::vector<double>> d_OutTipError;
//    core::DataLinkOut<std::vector<double>> d_OutAngleError;
//    core::DataLinkOut<std::vector<double>> d_OutStressAverage;

//    core::DataLinkOut<std::map<std::string, std::vector<double>> > d_OutError;
//    core::DataLinkOut<std::vector<Vec4d>> d_OutError;
//    core::DataLinkOut<double> d_OutTipError;
//    core::DataLinkOut<double> d_OutAngleError;
//    core::DataLinkOut<double> d_OutStressAverage;
    std::ofstream* outfile;
    std::ofstream* outfileAngular;
    std::ofstream* outfileStress;
    std::ofstream* outfileMarkersDiff;

    DataExporter()
        : d_scheduler(initSignal(&d_scheduler,"scheduler","scheduler"))
        , d_FilePath(initLink( &d_FilePath, "filePath", "File Path"))
        , d_FilePathAngular(initLink( &d_FilePathAngular, "filePathAngle", "File Path"))
        , d_FilePathStress(initLink( &d_FilePathStress, "filePathStress", "File Path"))
        , d_FilePathMarkersDiff(initLink( &d_FilePathMarkersDiff, "filePathMarkersDiff", "File Path for markers differences"))
        , d_dataBlock1(initLink(&d_dataBlock1, "tipPos", "Block Data To Save"))
        , d_dataBlock2(initLink(&d_dataBlock2, "ciblePos", "Block Data To Save"))
        , d_startSaveValue(initLink(&d_startSaveValue, "saveValue", "Block Data To Save"))
        , d_endReached(initLink(&d_endReached, "endReached", "endReached"))
        , d_tangeant(initLink(&d_tangeant, "tangeant", "tangeant"))
        , d_needle(initLink(&d_needle, "needle", "needle"))       
        , d_dQ(initLink(&d_dQ, "dQ", "dq"))
        , d_stress(initLink(&d_stress, "stress", "stress"))
        , d_markersDiff(initLink(&d_markersDiff, "markersDiff", "markers errors differences"))
//        , d_OutError(initLink(&d_OutError, "outError", " error out"))
//        , d_OutAngleError(initLink(&d_OutAngleError, "outAngleError", "angle error out"))
//        , d_OutStressAverage(initLink(&d_OutStressAverage, "outStressAverage", "stress out"))
    {
        installTask("save",std::bind(&DataExporter::saveDataToFile,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_FilePath, &d_FilePathAngular, &d_FilePathStress, &d_FilePathMarkersDiff,
                                                                          &d_dataBlock1,&d_dataBlock2, &d_stress, &d_markersDiff,
                                                                          &d_tangeant,&d_needle}))
                .addInputs(core::TaskInput_OnSignal::create({&d_scheduler}))
                .addInputs(core::TaskInput_OnTaskValidation::create());


    }

    virtual void init() override {
        angle = 0;
        m_flushed = false;
        m_stressAvg.clear();
        m_currentError = 999.99;
        if (d_FilePath.isConnected() && d_FilePath.getValue().length() != 0){

            m_fileName.setPath(d_FilePath.getValue());

            const std::string& filename = m_fileName.getFullPath();
            std::cout<< "file Pos"<< filename << std::endl;
            if (!filename.empty())
            {
                outfile = new std::ofstream(filename.c_str(),  std::ios_base::out | std::ios_base::app | std::ios_base::ate);

                if( !outfile->is_open() )
                {
                    std::cout<< "Error creating file "<< m_fileName.getPath();
                    delete outfile;
                    outfile = NULL;
                }
                else{
                    m_initialized = true;
                }
            }
        }

        if (d_FilePathAngular.isConnected() && d_FilePathAngular.getValue().length() != 0){
            m_fileNameAngular.setPath(d_FilePathAngular.getValue());
            const std::string& filenameAngular = m_fileNameAngular.getFullPath();
            std::cout<< "file Angular"<< filenameAngular << std::endl;
            if (!filenameAngular.empty())
            {
                outfileAngular = new std::ofstream(filenameAngular.c_str(), std::ios_base::app | std::ios_base::ate);

                if( !outfileAngular->is_open() )
                {
                    std::cout<< "Error creating file "<< m_fileNameAngular.getPath();
                    delete outfileAngular;
                    outfileAngular = NULL;
                }
                else{
                    m_initialized = true;
                }
            }
        }

        if (d_FilePathStress.isConnected() && d_FilePathStress.getValue().size() !=0){

            m_fileNameStress.setPath(d_FilePathStress.getValue());
            const std::string& fileNameStress = m_fileNameStress.getFullPath();
            std::cout<< "file Stress"<< fileNameStress << std::endl;
            if (!fileNameStress.empty())
            {
                outfileStress = new std::ofstream(fileNameStress.c_str(), std::ios_base::app | std::ios_base::ate);

                if( !outfileStress->is_open() )
                {
                    std::cout<< "Error creating file "<< m_fileNameStress.getPath();
                    delete outfileStress;
                    outfileStress = NULL;
                }
                else{
                    m_initialized = true;
                }
            }
        }

        if (d_FilePathMarkersDiff.isConnected() && d_FilePathMarkersDiff.getValue().length() != 0){

            m_fileNameMarkersDiff.setPath(d_FilePathMarkersDiff.getValue());

            const std::string& filename = m_fileNameMarkersDiff.getFullPath();
            std::cout<< "file markers"<< filename << std::endl;
            if (!filename.empty())
            {
                outfileMarkersDiff = new std::ofstream(filename.c_str(),  std::ios_base::out | std::ios_base::app | std::ios_base::ate);

                if( !outfileMarkersDiff->is_open() )
                {
                    std::cout<< "Error creating file "<< m_fileName.getPath();
                    delete outfileMarkersDiff;
                    outfileMarkersDiff = NULL;
                }
                else{
                    m_initialized = true;
                }
            }
        }


    }

    virtual void saveDataToFile(core::TaskEvent*){

                m_dataBlock1 = d_dataBlock1.getValue();
                m_dataBlock2 = d_dataBlock2.getValue();
                m_needle     = d_needle.getValue();
                m_stress     = d_stress.getValue();
//                m_markersDiff = d_markersDiff.getValue();
                std::map<std::string, std::vector<double>> outError;


//                 std::cout << "m_initialized:" << m_initialized << std::endl;
//                 std::cout << "d_startSaveValue:" << d_startSaveValue.getValue() << std::endl;
//                 std::cout << "d_endReached:" << d_endReached.getValue() << std::endl;

                //Just recording data
                if(m_initialized && d_startSaveValue.getValue() && !d_endReached.getValue()){
//                     std::cout << "Recording data" << std::endl;
                    double error = (m_dataBlock1[0]-m_dataBlock2).norm();
                    tipError.push_back(error);
                    Vec3d needleOri = (m_needle.at(1).getCenter() - m_needle.at(0).getCenter()).normalized();
                    double angle = acos(dot(needleOri,d_tangeant.getValue()));
                    angleError.push_back(angle);
                    double stress = std::accumulate(m_stress.begin(),m_stress.end(),0.0) / m_stress.size();
                    m_stressAvg.push_back(stress);
                    Vec4d tuple = Vec4d(error,angle,stress,0.0);
                    m_OutError.push_back(tuple);
                    m_markersDiff.push_back(d_markersDiff.getValue());

                }
                else{
                    // Needle Tip reached, saving
                    if (m_initialized && d_startSaveValue.getValue() && d_endReached.getValue()){
//                        std::cout << "d_endReached:" << d_endReached.getValue() << std::endl;
                        std::vector<double> d = d_dQ.getValue();
                        dQ = Vec6d(d[0],d[1],d[2],d[3],d[4],d[5]);
                        double error = (m_dataBlock1[0]-m_dataBlock2).norm();
//                        bool small =  error < dQ.norm() ;
//                        std::cout << "Flushed :" << m_flushed << std::endl;
                        std::cout << "dQ.norm :" << dQ.norm() << std::endl;
//                        std::cout << "error   :" << error << std::endl;
                            if (!m_flushed && d_endReached.getValue() && dQ.norm() < 0.0001 && error > m_currentError  )  {
    //                        if (!m_flushed && error < dQ.norm() && error < 2.7) {

//                            std::cout <<"Flush vectors to file" << std::endl;
                            if(!outfile->is_open()){
                                m_fileName = d_FilePath.getValue();
                                const std::string& filename = m_fileName.getFullPath();
                                outfile->open(filename.c_str(), std::ios_base::app | std::ios_base::ate);

                            }

                            if(!outfileAngular->is_open()){
                                m_fileNameAngular = d_FilePathAngular.getValue();
                                const std::string& filenameAngular = m_fileNameAngular.getFullPath();
                                outfileAngular->open(filenameAngular.c_str(), std::ios_base::app | std::ios_base::ate);

                            }

                            if(!outfileStress->is_open()){
                                m_fileNameStress = d_FilePathStress.getValue();
                                const std::string& fileNameStress = m_fileNameStress.getFullPath();
                                outfileStress->open(fileNameStress.c_str(), std::ios_base::app | std::ios_base::ate);

                            }

                            if(!outfileMarkersDiff->is_open()){
                                m_fileNameMarkersDiff = d_FilePathMarkersDiff.getValue();
                                const std::string& fileNameMarkersDiff = m_fileNameMarkersDiff.getFullPath();
                                outfileMarkersDiff->open(fileNameMarkersDiff.c_str(), std::ios_base::app | std::ios_base::ate);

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
                            else{
                                m_currentError = error;
                            }
                    }
                    else
                        return ;
                }
    }

private:

    std::vector<Vec3d>   m_dataBlock1;
    Vec3d                m_dataBlock2;
    std::vector<Rigid3d> m_needle;
    double               angle;
    core::Filename       m_fileName;
    core::Filename       m_fileNameAngular;
    core::Filename       m_fileNameStress;
    core::Filename       m_fileNameMarkersDiff;
    bool                 m_initialized = false;
    std::vector<double>  tipError;
    std::vector<double>  angleError;
    Vec6d                dQ;
    bool                 m_flushed = false;
    std::vector<double>  m_stress;
    std::vector<double>  m_stressAvg;
    std::vector<Vec4d>   m_OutError;
    std::vector<double>  m_markersDiff;
    double               m_currentError;
};

}
