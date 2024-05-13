#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic pop


#include <assist/core/type/RigidTypes.h>
#include <assist/core/type/vector.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/factory/TypeConvFactory.h>
#include <concepts>
#include <iomanip>


namespace assist::utils  {


class PointSelector : public Vec3d {
public:

    PointSelector() : Vec3d() {}

    PointSelector(Vec3d x) : Vec3d(x) {}

    void operator=(Vec3d& x) { *this = x; }



    friend inline std::istream& operator >> ( std::istream& in, PointSelector & point) {
        std::vector<double> point_tmp;
        while (!in.eof()) {
            double v;
            in>>v;

            if(!in.fail())
                point_tmp.push_back(v);
            else break;
        }

        for (unsigned i=0;i<point_tmp.size();i++) point[i] = point_tmp[i];

        return in;
    }

    friend inline std::ostream& operator << (std::ostream& out, const PointSelector & point) {
        for (unsigned i=0;i<point.size();i++) {
            out << point[i] ;

            if(i<(point.size()-1)) out << " ";
        }
        return out;
    }



//    int DataRobotClass = assist::core::RegisterObject("DataRobotClass")
//    .add_data<RobotJoints>()
//    .add_data<transform::RobotTransform>();



    int conv = assist::core::TypeConvFactory::RegisterConversion("")

    .add<Vec3d,PointSelector>([](const Vec3d *res,PointSelector *data){
        for(unsigned i=0; i<res->size(); i++)
            (*data)[i] = (*res)[i];
    })
    .add<PointSelector,Vec3d>([](const PointSelector *res, Vec3d *data){
        for (unsigned i=0; i< res->size(); i++)
            (*data)[i] = (*res)[i];

    })

    .add<std::vector<Vec3d>,PointSelector>([](const std::vector<Vec3d> *res,PointSelector *data){
        if((*res).size() > 0)
            for(unsigned i=0; i<res->at(0).size(); i++)
                (*data)[i] = res->at(0)[i];
    })
    .add<PointSelector,std::vector<Vec3d>>([](const PointSelector *res, std::vector<Vec3d> *data){
        Vec3d item;
        data->clear();
        for (unsigned i=0; i< res->size(); i++){
            item[i] = (*res)[i];
        }
        (*data).push_back(item);

    });
};

//typedef typename Eigen::VectorX<bool> bJoints;

}

