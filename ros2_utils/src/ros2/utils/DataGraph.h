#pragma once

#include <istream>
#include <vector>

namespace ros2::utils {

class DataGraph {
public:

    DataGraph() {}

    friend std::istream& operator >> ( std::istream& in, DataGraph & /*d*/) { return in; }

    /// Write to an output stream
    friend std::ostream& operator << ( std::ostream& out, const DataGraph & /*d*/) { return out; }

    void addValue(double x,double y) {
        m_pair.push_back(std::pair<double,double>(x,y));
    }

    void clear() {
        m_pair.clear();
    }

    const std::vector<std::pair<double,double> > & getData() const {
        return m_pair;
    }

protected:
    std::vector<std::pair<double,double> > m_pair;
};

}
