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
    Params<assist::core::Filename> d_FilePath;
    core::DataLinkIn<std::vector<Vec3d>> d_dataBlock1;
    core::DataLinkIn<Vec3d>              d_dataBlock2;
    std::ofstream* outfile;

    DataExporter()
        :d_FilePath(initParams( &d_FilePath, assist::core::Filename("../Data/InverseData.bin"), "filePath", "File Path"))
        , d_dataBlock1(initLink(&d_dataBlock1, "dataBlock1", "Block Data To Save"))
        , d_dataBlock2(initLink(&d_dataBlock2, "dataBlock2", "Block Data To Save"))
    {
        installTask("save",std::bind(&DataExporter::saveDataToFile,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_dataBlock1,&d_dataBlock2}))
                .addInputs(core::TaskInput_OnModification::create({&d_dataBlock1,&d_dataBlock2}))
                .addInputs(core::TaskInput_OnTaskValidation::create());


    }

    virtual void init() override {
        m_fileName = d_FilePath.getValue();
        const std::string& filename = m_fileName.getFullPath();
        std::cout<< "file "<< filename << std::endl;
        if (!filename.empty())
        {
            outfile = new std::ofstream(filename.c_str(), std::ios_base::app | std::ios_base::ate);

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

    virtual void saveDataToFile(core::TaskEvent*){

        m_dataBlock1 = d_dataBlock1.getValue();
        m_dataBlock2 = d_dataBlock2.getValue();

        if(m_initialized){
            if(!outfile->is_open()){
                m_fileName = d_FilePath.getValue();
                const std::string& filename = m_fileName.getFullPath();
                outfile->open(filename.c_str(), std::ios_base::app | std::ios_base::ate);
            }
            double error = (m_dataBlock1[0]-m_dataBlock2).norm();
            (*outfile) << error << " ";
            outfile->close();
        }
        else{
            return ;
        }
    }

    void open(){

    }

private:

    std::vector<Vec3d> m_dataBlock1;
    Vec3d              m_dataBlock2;
    core::Filename     m_fileName;
    bool               m_initialized = false;
};

}
