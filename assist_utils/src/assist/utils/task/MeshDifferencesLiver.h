#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/type/FileName.h>
#include <assist/core/type/vector.h>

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

    std::ofstream* outfile;

    MeshDifferencesLiver()
        : d_Surface_1(initLink(&d_Surface_1, "Surface_1", "Surface 1"))
        , d_Surface_2(initLink(&d_Surface_2, "Surface_2", "Surface 2"))
        , d_Liver_1(initLink(&d_Liver_1, "Liver_1", "Liver 1"))
        , d_Liver_2(initLink(&d_Liver_2, "Liver_2", "Liver 2"))
        , d_MaxInspiration(initLink(&d_MaxInspiration, "Inspiration", "Inspiration"))
        , d_MaxExpiration(initLink(&d_MaxExpiration, "Expiration", "Expiration"))
        , d_averageSurfaceDifferences(initLink(&d_averageSurfaceDifferences, "avgdiffSurface", "Differences in Surfaces"))
        , d_averageVolumeDifferences(initLink(&d_averageVolumeDifferences, "avgdiffVolumes", "Differences in Volumes"))
        , d_FilePath(initLink( &d_FilePath, "filePath", "File Path"))

    {
        installTask("Compute", std::bind(&MeshDifferencesLiver::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_Surface_1,&d_Surface_2, &d_averageSurfaceDifferences,
                                                                          &d_Liver_1, &d_Liver_2, &d_averageVolumeDifferences,
                                                                          &d_FilePath,&d_MaxInspiration, &d_MaxExpiration}))
                .addInputs(core::TaskInput_OnModification::create({&d_Surface_1,&d_Surface_2,&d_Liver_1,&d_Liver_2}))
                .addInputs(core::TaskInput_OnTaskValidation::create());

    }

    virtual void init() override {

        if (d_FilePath.isConnected() && d_FilePath.getValue().length() != 0){

            m_fileName.setPath(d_FilePath.getValue());

            const std::string& filename = m_fileName.getFullPath();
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



    }

    virtual void execute(core::TaskEvent* ) {
        double diffS = 0;
        double diffV = 0;
        int sizeSurface1 = d_Surface_1.getValue().size();
        int sizeSurface2 = d_Surface_2.getValue().size();
        int sizeVolume1 = d_Liver_1.getValue().size();
        int sizeVolume2 = d_Liver_2.getValue().size();

        if (sizeSurface1 == sizeSurface2 && sizeSurface1 > 0){
            for (int i = 0; i < sizeSurface1; i++)
                diffS += ((d_Surface_1.getValue().at(i) - d_Surface_2.getValue().at(i)).norm());

            d_averageSurfaceDifferences.setValue(diffS/sizeSurface1);
        }

        if (sizeVolume1 == sizeVolume2 && sizeVolume2 > 0){
            for (int i = 0; i < sizeVolume1; i++)
                diffV += ((d_Liver_1.getValue().at(i) - d_Liver_2.getValue().at(i)).norm());

            d_averageVolumeDifferences.setValue(diffV/sizeVolume1);
        }

        if (d_MaxInspiration.getValue())
            m_beginCycle = true;

        if (d_MaxExpiration.getValue())
            m_endCycle = true;



        if(m_initialized && m_beginCycle){
            std::cout << "Begin Cycle" << std::endl;

            if (!m_endCycle){
                std::cout << "Recording" << std::endl;
                m_errorSurface += diffS/sizeSurface1;
                m_errorVolume  += diffV/sizeVolume1;
                m_surfaceError.push_back(diffS/sizeSurface1);
                m_volumeError.push_back(diffV/sizeVolume1);

            }
            else{
                //flush
                std::cout << "Write Data    " << std::endl;
                std::cout << m_surfaceError << "\n";
                std::cout << m_volumeError << "\n";



                std::cout << "Average surface:" <<  m_errorSurface/m_surfaceError.size() << std::endl;
                std::cout << "Average Volume :" <<  m_errorVolume/m_volumeError.size() << std::endl;
                m_errorSurface = m_errorVolume = 0.0;
                if(!outfile->is_open()){
                    m_fileName = d_FilePath.getValue();
                    const std::string& filename = m_fileName.getFullPath();
                    outfile->open(filename.c_str(), std::ios_base::app | std::ios_base::ate);
                }

                (*outfile) << m_surfaceError << "\n";
                (*outfile) << m_volumeError << "\n";

                m_initialized = false;

                outfile->close();
            }



        }
    }




private:
    bool                 m_initialized = false;
    bool                 m_beginCycle = false;
    bool                 m_endCycle = false;
    core::Filename       m_fileName;
    double m_errorSurface = 0;
    double m_errorVolume  = 0;
    std::vector<double>  m_surfaceError;
    std::vector<double>  m_volumeError;

};

}
