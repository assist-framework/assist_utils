#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/FileName.h>
#include <assist/core/model/tasks/TaskPolicy.h>
#include <random>
#include <fstream>
#include <assist/core/type/Vec.h>

namespace assist::utils {

class TrajectoryGeneration : public core::TaskNode {
private:
    core::Filename m_fileName;
    std::ofstream* outfile;
    std::vector<Vec3d> m_tumorsPoints;

public:
    core::DataLinkIn<Vec3d> d_SkinStart;
    core::DataLinkIn<Vec3d> d_LiverStart;
    core::DataLinkIn<int> d_tumorCount;
    core::DataLinkIn<double> d_angle;
    core::DataLinkIn<std::string> d_tumorListFile;
    core::DataLinkOut<std::vector<Vec3d>> d_tumorsPoints;
    core::DataLinkIn<double> d_distance;

    // Internal task class
    class Task_TrajectoryGeneration
        : public core::LocalTask<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation>
    {
    public:
        Task_TrajectoryGeneration(const core::BaseInitTask & init)
            : LocalTaskType(init)
        {
            m_owner = dynamic_cast<TrajectoryGeneration *>(init.m_owner);
        }

        void on_modification(core::TaskEvent_Modification *) override {
            m_owner->calculate();
        }

        void on_validation(core::TaskEvent_TaskValidation * ) override {
            on_modification(nullptr);
        }

    private:
        TrajectoryGeneration* m_owner;
    };

    Task_TrajectoryGeneration m_task;

    TrajectoryGeneration()
    : d_SkinStart(initLink(&d_SkinStart, "skinStart", "Start point of the skin"))
    , d_LiverStart(initLink(&d_LiverStart, "liverStart", "Start point of the liver"))
    , d_tumorCount(initLink(&d_tumorCount, "tumorCount", "Number of tumors to generate"))
    , d_distance(initLink(&d_distance, "d_distance", "Distance along the trajectory"))
    , d_angle(initLink(&d_angle, "angle", "Maximum cone angle for trajectory"))
    , d_tumorListFile(initLink(&d_tumorListFile, "tumorListFile", "Optional file path to save tumor points"))
    , d_tumorsPoints(initLink(&d_tumorsPoints, "tumorsPoints", "Generated tumor points"))
    , m_task(_init("Compute", "Generate tumor points along a cone trajectory"))
    {
        m_task.addRequirements(core::TaskRequirement_Connected::create({
            &d_SkinStart, &d_LiverStart, &d_tumorCount,
            &d_distance, &d_tumorsPoints, &d_angle, &d_tumorListFile
        }));

        m_task.addInputModification({&d_SkinStart, &d_LiverStart, &d_distance, &d_angle, &d_tumorCount});
    }

    virtual void init() override {
        if (d_tumorListFile.isConnected() && !d_tumorListFile.getValue().empty()) {
            m_fileName.setPath(d_tumorListFile.getValue());
            const std::string& filename = m_fileName.getFullPath();

            if (!filename.empty()) {
                outfile = new std::ofstream(filename.c_str(), std::ios_base::out | std::ios_base::app | std::ios_base::ate);
                if (!outfile->is_open()) {
                    std::cerr << "Error creating file " << m_fileName.getPath() << std::endl;
                    delete outfile;
                    outfile = nullptr;
                }
            }
        }
    }

    void calculate() {
        Vec3d norm = (d_LiverStart.getValue() - d_SkinStart.getValue()).normalized();

        std::vector<Vec3d> tumors = generateConePoints(
            d_SkinStart.getValue(),
            d_LiverStart.getValue(),
            d_distance.getValue(),
            d_tumorCount.getValue(),
            d_angle.getValue()
        );

        d_tumorsPoints.setValue(tumors);
        saveTumorsToFile();
    }

    void saveTumorsToFile() {
        m_tumorsPoints = d_tumorsPoints.getValue();
        if (!outfile || !outfile->is_open()) {
            m_fileName.setPath(d_tumorListFile.getValue());
            const std::string& filename = m_fileName.getFullPath();
            outfile = new std::ofstream(filename.c_str(), std::ios_base::app | std::ios_base::ate);
        }

        for (const auto& tumor : m_tumorsPoints) {
            (*outfile) << tumor << "\n";
        }
        outfile->close();
    }

    std::vector<Vec3d> generateConePoints(
        const Vec3d& p1,
        const Vec3d& p2,
        double dLength,
        std::size_t count = 1000,
        double maxAngleDeg = 30.0
    ) {
        auto dot = [](const Vec3d& a, const Vec3d& b) { return a[0]*b[0] + a[1]*b[1] + a[2]*b[2]; };
        auto cross = [](const Vec3d& a, const Vec3d& b) {
            return Vec3d(a[1]*b[2] - a[2]*b[1],
                         a[2]*b[0] - a[0]*b[2],
                         a[0]*b[1] - a[1]*b[0]);
        };
        auto norm = [&](const Vec3d& a) { return std::sqrt(dot(a,a)); };
        auto normalize = [&](const Vec3d& a) {
            double n = norm(a);
            if (n <= 0.0) return Vec3d(0.0,0.0,1.0);
            return Vec3d(a[0]/n, a[1]/n, a[2]/n);
        };

        Vec3d axis = normalize(p2 - p1);
        Vec3d tmp = std::fabs(axis[0]) < 0.9 ? Vec3d(1,0,0) : Vec3d(0,1,0);
        Vec3d u = normalize(cross(axis, tmp));
        Vec3d v = cross(axis, u);

        std::random_device rd;
        std::mt19937_64 gen(rd());
        std::uniform_real_distribution<double> uni01(0.0, 1.0);
        std::uniform_real_distribution<double> uniPhi(0.0, 2.0*M_PI);

        const double alpha = maxAngleDeg * M_PI / 180.0;
        const double cosAlpha = std::cos(alpha);

        std::vector<Vec3d> out;
        out.reserve(count);

        for (std::size_t i=0; i<count; ++i) {
            double z   = cosAlpha + (1.0 - cosAlpha) * uni01(gen);
            double phi = uniPhi(gen);
            double r   = std::sqrt(std::max(0.0, 1.0 - z*z));

            Vec3d dir = Vec3d(
                u[0]* (r*std::cos(phi)) + v[0]* (r*std::sin(phi)) + axis[0]* z,
                u[1]* (r*std::cos(phi)) + v[1]* (r*std::sin(phi)) + axis[1]* z,
                u[2]* (r*std::cos(phi)) + v[2]* (r*std::sin(phi)) + axis[2]* z
            );

            Vec3d p3 = Vec3d(p2[0]+dLength*dir[0], p2[1]+dLength*dir[1], p2[2]+dLength*dir[2]);
            out.push_back(p3);
        }

        return out;
    }

    static const char* description() {
        return "TrajectoryGeneration task node: generates tumor points along a cone-shaped trajectory from skin to liver start points, optionally saving to file.";
    }
};

}
