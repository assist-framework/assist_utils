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

class DataExporterDirect : public core::TaskNode {
public:

    SignalIn<TaskEvent_Any> d_scheduler;
    core::DataLinkIn<std::string> d_FilePath;
    core::DataLinkIn<std::string> d_FilePathAngular;    
    core::DataLinkIn<std::vector<Vec3d>> d_dataBlock1;
    core::DataLinkIn<Vec3d>              d_dataBlock2;
    core::DataLinkIn<bool>               d_startSaveValue;
    core::DataLinkIn<bool>               d_endReached;
    core::DataLinkIn<Vec3d>              d_tangeant;
    core::DataLinkIn<std::vector<Rigid3d>> d_needle;
    // core::DataLinkIn<std::vector<double>>  d_stress;

    std::ofstream* outfile;
    std::ofstream* outfileAngular;


    DataExporterDirect()
        : d_scheduler(initSignal(&d_scheduler,"scheduler","scheduler"))
        , d_FilePath(initLink( &d_FilePath, "filePath", "File Path"))
        , d_FilePathAngular(initLink( &d_FilePathAngular, "filePathAngle", "File Path"))        
        , d_dataBlock1(initLink(&d_dataBlock1, "tipPos", "Block Data To Save"))
        , d_dataBlock2(initLink(&d_dataBlock2, "ciblePos", "Block Data To Save"))
        , d_startSaveValue(initLink(&d_startSaveValue, "saveValue", "Block Data To Save"))
        , d_endReached(initLink(&d_endReached, "endReached", "endReached"))
        , d_tangeant(initLink(&d_tangeant, "tangeant", "tangeant"))
        , d_needle(initLink(&d_needle, "needle", "needle"))           
        // , d_stress(initLink(&d_stress, "stress", "stress"))


    {
        installTask("save",std::bind(&DataExporterDirect::saveDataToFile,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_FilePath, &d_FilePathAngular,
                                                                          &d_dataBlock1,&d_dataBlock2,
                                                                          &d_tangeant,&d_needle}))
                .addInputs(core::TaskInput_OnSignal::create({&d_scheduler}))
                .addInputs(core::TaskInput_OnTaskValidation::create());


    }

    virtual void init() override {
        angle = 0;
        m_flushed = false;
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




    }

    virtual void saveDataToFile(core::TaskEvent*){

                m_dataBlock1 = d_dataBlock1.getValue();
                m_dataBlock2 = d_dataBlock2.getValue();
                m_needle     = d_needle.getValue();

                std::map<std::string, std::vector<double>> outError;

                //Just recording data
                if(m_initialized && d_startSaveValue.getValue() && !d_endReached.getValue()){
                    // std::cout << "Recording data" << std::endl;
                    double error = (m_dataBlock1[0]-m_dataBlock2).norm();
                    tipError.push_back(error);
                    Vec3d needleOri = (m_needle.at(1).getCenter() - m_needle.at(0).getCenter()).normalized();
                    double angle = acos(dot(needleOri,d_tangeant.getValue()));
                    angleError.push_back(angle);



                }
                else{
                    // Needle Tip reached, saving
                    if (m_initialized && d_startSaveValue.getValue() && d_endReached.getValue()){
//                        std::cout << "d_endReached:" << d_endReached.getValue() << std::endl;
                        // std::vector<double> d = d_dQ.getValue();
                        // dQ = Vec6d(d[0],d[1],d[2],d[3],d[4],d[5]);
                        double error = (m_dataBlock1[0]-m_dataBlock2).norm();
//                        bool small =  error < dQ.norm() ;
//                        std::cout << "Flushed :" << m_flushed << std::endl;
//                        std::cout << "error   :" << error << std::endl;
                            if (!m_flushed && d_endReached.getValue() &&  error > m_currentError  )  {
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

                            (*outfile) << tipError << "\n";
                            (*outfileAngular) << angleError << "\n";


                            m_flushed = true;
                            outfile->close();
                            outfileAngular->close();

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

    bool                 m_initialized = false;
    std::vector<double>  tipError;
    std::vector<double>  angleError;
    Vec6d                dQ;
    bool                 m_flushed = false;

    std::vector<Vec4d>   m_OutError;

    double               m_currentError;
};

}
