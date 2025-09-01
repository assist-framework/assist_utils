#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskPolicy.h>
#include <random>
namespace assist::utils {

class TrajectoryGeneration : public core::TaskNode {


public:
    core::DataLinkIn<Vec3d> d_SkinStart;
    core::DataLinkIn<Vec3d> d_LiverStart;
    core::DataLinkOut<Vec3d> d_LiverEnd;
    core::DataLinkIn<double> d_Distance;
    core::DataLinkOut<std::vector<Vec3d>> d_tumorsPoints;

    TrajectoryGeneration()
        : d_SkinStart(initLink(&d_SkinStart, "skinStart", "Start Point of Skin"))
        , d_LiverStart(initLink(&d_LiverStart, "LiverStart", "Start Point of Liver"))
        , d_LiverEnd(initLink(&d_LiverEnd, "LiverEnd", "Liver Tumor"))
        , d_Distance(initLink(&d_Distance, "d_Distance", "d_Distance"))
        , d_tumorsPoints(initLink(&d_tumorsPoints, "d_tumorsPoints", "tumors"))

    {
        installTask("Compute", std::bind(&TrajectoryGeneration::calculate,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_SkinStart,&d_LiverStart,&d_LiverEnd,
                                                                          &d_Distance, &d_tumorsPoints}))
                .addInputs(core::TaskInput_OnModification::create({&d_SkinStart,&d_LiverStart,&d_Distance}))
                .addInputs(core::TaskInput_OnTaskValidation::create());
    }


    virtual void calculate(core::TaskEvent* ) {

        Vec3d norm = (d_LiverStart.getValue() - d_SkinStart.getValue()).normalized();
        d_LiverEnd.setValue(d_LiverStart.getValue() + norm * d_Distance.getValue());

        std::vector<Vec3d> tumors = generateConePoints(d_SkinStart.getValue(),d_LiverStart.getValue(), 70,500,20);
        d_tumorsPoints.setValue(tumors);
    }


    std::vector<Vec3d> generateConePoints(const Vec3d& p1,
                       const Vec3d& p2,
                       double dLength,
                       std::size_t count = 1000,
                       double maxAngleDeg = 30.0)
    {
        auto dot = [](const Vec3d& a, const Vec3d& b) {
            return a[0]*b[0] + a[1]*b[1] + a[2]*b[2];
        };
        auto cross = [](const Vec3d& a, const Vec3d& b) {
            return Vec3d(
                a[1]*b[2] - a[2]*b[1],
                a[2]*b[0] - a[0]*b[2],
                a[0]*b[1] - a[1]*b[0]
                );
        };
        auto norm = [&](const Vec3d& a) {
            return std::sqrt(dot(a,a));
        };
        auto normalize = [&](const Vec3d& a) {
            double n = norm(a);
            if (n <= 0.0) return Vec3d(0.0, 0.0, 1.0); // fallback
            return Vec3d(a[0]/n, a[1]/n, a[2]/n);
        };

        // Axis is along (p1 -> p2)
        Vec3d axis = normalize(p2 - p1);

        // Build an orthonormal basis (u, v, axis)
        Vec3d tmp = std::fabs(axis[0]) < 0.9 ? Vec3d(1.0, 0.0, 0.0) : Vec3d(0.0, 1.0, 0.0);
        Vec3d u = normalize(cross(axis, tmp));
        Vec3d v = cross(axis, u); // already orthonormal if u, axis are

        // Random generators
        std::random_device rd;
        std::mt19937_64 gen(rd());
        std::uniform_real_distribution<double> uni01(0.0, 1.0);
        std::uniform_real_distribution<double> uniPhi(0.0, 2.0*M_PI);

        const double alpha = maxAngleDeg * M_PI / 180.0;
        const double cosAlpha = std::cos(alpha);

        // Sample uniformly over the spherical cap (angle <= alpha)
        // Choose z = cos(theta) uniformly in [cosAlpha, 1], phi uniformly in [0, 2π)
        std::vector<Vec3d> out;
        out.reserve(count);

        for (std::size_t i = 0; i < count; ++i) {
            double z   = cosAlpha + (1.0 - cosAlpha) * uni01(gen);  // z in [cosAlpha, 1]
            double phi = uniPhi(gen);
            double r   = std::sqrt(std::max(0.0, 1.0 - z*z));       // sin(theta)

            // Local direction in the basis
            Vec3d dir = Vec3d(
                u[0]* (r*std::cos(phi)) + v[0]* (r*std::sin(phi)) + axis[0]* z,
                u[1]* (r*std::cos(phi)) + v[1]* (r*std::sin(phi)) + axis[1]* z,
                u[2]* (r*std::cos(phi)) + v[2]* (r*std::sin(phi)) + axis[2]* z
                );
            // Place p3 at distance dLength from p2
            Vec3d p3 = Vec3d(p2[0] + dLength*dir[0],
                             p2[1] + dLength*dir[1],
                             p2[2] + dLength*dir[2]);
            out.push_back(p3);
        }

        return out;
    }

};
}

