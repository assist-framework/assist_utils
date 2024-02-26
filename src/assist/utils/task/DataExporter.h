#pragma once


#include <assist/core/model/Base.h>
#include <assist/core/model/TaskNode.h>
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

using std::begin, std::end;

namespace assist::utils {

class DataExporter : public core::TaskNode {
public:
//    Params<assist::core::Filename> d_FilePath;
//    Params<assist::core::Filename> d_FilePathAngular;

    core::DataLinkIn<std::string> d_FilePath;
    core::DataLinkIn<std::string> d_FilePathAngular;
    core::DataLinkIn<std::vector<Vec3d>> d_dataBlock1;
    core::DataLinkIn<Vec3d>              d_dataBlock2;
    core::DataLinkIn<bool>               d_startSaveValue;
    core::DataLinkIn<bool>               d_endReached;
    core::DataLinkIn<Vec3d>              d_tangeant;
    core::DataLinkIn<std::vector<Rigid3d>> d_needle;
    core::DataLinkIn<std::vector<double>> d_dQ;
    std::ofstream* outfile;
    std::ofstream* outfileAngular;

    DataExporter()
        : d_FilePath(initLink( &d_FilePath, "filePath", "File Path"))
        , d_FilePathAngular(initLink( &d_FilePathAngular, "filePathAngle", "File Path"))
        , d_dataBlock1(initLink(&d_dataBlock1, "tipPos", "Block Data To Save"))
        , d_dataBlock2(initLink(&d_dataBlock2, "ciblePos", "Block Data To Save"))
        , d_startSaveValue(initLink(&d_startSaveValue, "saveValue", "Block Data To Save"))
        , d_endReached(initLink(&d_endReached, "endReached", "endReached"))
        , d_tangeant(initLink(&d_tangeant, "tangeant", "tangeant"))
        , d_needle(initLink(&d_needle, "needle", "needle"))
        , d_dQ(initLink(&d_dQ, "dQ", "dq"))
    {
        installTask("save",std::bind(&DataExporter::saveDataToFile,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_FilePath, &d_FilePathAngular,
                                                                          &d_dataBlock1,&d_dataBlock2,
                                                                          &d_tangeant,&d_needle, &d_dQ}))
                .addInputs(core::TaskInput_OnModification::create({&d_dataBlock1,&d_dataBlock2,
                                                                   &d_tangeant,&d_needle, &d_dQ}))
                .addInputs(core::TaskInput_OnTaskValidation::create());


    }

    virtual void init() override {
        angle = 0;
        m_flushed = false;
        m_fileName.setPath(d_FilePath.getValue());
        const std::string& filename = m_fileName.getFullPath();
//        std::cout<< "file "<< filename << std::endl;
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
        m_fileNameAngular.setPath(d_FilePathAngular.getValue());
        const std::string& filenameAngular = m_fileNameAngular.getFullPath();
//        std::cout<< "file Angular"<< filenameAngular << std::endl;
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

    virtual void saveDataToFile(core::TaskEvent*){

        m_dataBlock1 = d_dataBlock1.getValue();
        m_dataBlock2 = d_dataBlock2.getValue();
        m_needle     = d_needle.getValue();

        if(m_initialized && d_startSaveValue.getValue() && !d_endReached.getValue()){

            double error = (m_dataBlock1[0]-m_dataBlock2).norm();
            tipError.push_back(error);
            Vec3d needleOri = (m_needle.at(1).getCenter() - m_needle.at(0).getCenter()).normalized();
            double angle = acos(dot(needleOri,d_tangeant.getValue()));
            angleError.push_back(angle);

        }
        else{
            if (m_initialized && d_startSaveValue.getValue() && d_endReached.getValue()){
                std::vector<double> d = d_dQ.getValue();
                dQ = Vec6d(d[0],d[1],d[2],d[3],d[4],d[5]);
                if (dQ.norm()<0.01 && !m_flushed){
                    std::cout <<"Flush vectors to file" << std::endl;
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
};

}
