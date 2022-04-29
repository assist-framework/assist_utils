#pragma once

#include <istream>
#include <iostream>
#include <vector>

namespace ros2::utils {

class DataGraph {
public:

    DataGraph() {
        m_pair.resize(7);
        m_max_length = 300;
    }

    friend std::istream& operator >> ( std::istream& in, DataGraph & /*d*/) { return in; }

    /// Write to an output stream
    friend std::ostream& operator << ( std::ostream& out, const DataGraph & /*d*/) { return out; }

    void addValue(double x,double y, int iGraph) {
//        std::cout << "m_pair.size:" << m_pair.size() << std::endl;
        if (iGraph < m_pair.size()){
            if (m_pair.at(iGraph).size() == m_max_length){
                m_pair.at(iGraph).erase(m_pair.at(iGraph).begin());
            }
            m_pair.at(iGraph).push_back(std::pair<double,double>(x,y));
            m_data_length = m_pair.at(iGraph).size();
        }
    }

    void clear() {
        m_pair.clear();
    }

    const std::vector<std::vector<std::pair<double,double>>> & getData() const {
        return m_pair;
    }

    const unsigned getDataLength() const {
        return m_data_length;
    }

protected:
    std::vector<std::vector<std::pair<double,double>>> m_pair;
    unsigned m_data_length;
    unsigned m_max_length;
};

}
