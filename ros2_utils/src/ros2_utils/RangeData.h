#pragma once

#include <sofa/core/objectmodel/BaseObject.h>
#include <sofa/core/objectmodel/DataCallback.h>
#include <sofa/type/fixed_array.h>

namespace ros2::utils {

template <int C>
class TRange {
public:
    typedef sofa::type::fixed_array<double, C> Value;

    TRange(const Value & val = Value(), double max = 255, double min = 0, int interval = 1)
    : m_max(max), m_min(min), m_val(val), m_interval(interval) {}

    friend std::istream& operator>>(std::istream& in, TRange& t) {
        in >> t.m_val;
        return in;
    }

    /// Write to an output stream
    friend std::ostream& operator<<(std::ostream& out, const TRange& t) {
        out << t.m_val;
        return out;
    }

    double operator[](int i) const { return m_val[i]; }

    void setVal(int i, double v) {
        if (v < m_min)
            v = m_min;
        else if (v > m_max)
            v = m_max;

        m_val[i] = v;
    }

    double min() const { return m_min; }

    double max() const { return m_max; }

    int interval() const { return m_interval; }

    void setInterval(double min, double max, int interval) const {
        m_min      = min;
        m_max      = max;
        m_interval = interval;
    }

protected:
    double m_max, m_min;
    Value m_val;
    int m_interval;
};

template <>
class TRange<1> {
   public:
    TRange(double val = 0, double max = 255, double min = 0, int interval = 1) : m_max(max), m_min(min), m_val(val), m_interval(interval) {}

    void setVal(double v) {
        if (v < m_min)
            v = m_min;
        else if (v > m_max)
            v = m_max;

        m_val = v;
    }

    double getValue() const { return m_val; }

    operator double() const { return getValue(); }

    double operator=(double v) {
        setVal(v);
        return m_val;
    }

    double operator=(unsigned v) {
        setVal(v);
        return m_val;
    }

    bool inc() {
        if (m_val >= m_max) return false;
        m_val += m_interval;
        return true;
    }

    double min() const { return m_min; }

    double max() const { return m_max; }

    int interval() const { return m_interval; }

    void setInterval(double min, double max, int interval) const {
        m_min      = min;
        m_max      = max;
        m_interval = interval;
    }

    friend std::istream& operator>>(std::istream& in, TRange<1>& t) {
        in >> t.m_val;
        return in;
    }

    /// Write to an output stream
    friend std::ostream& operator<<(std::ostream& out, const TRange<1>& t) {
        out << t.m_val;
        return out;
    }

    double operator[](int /*i*/) const { return m_val; }

    void setVal(int /*i*/, double v) {
        if (v < m_min)
            v = m_min;
        else if (v > m_max)
            v = m_max;

        m_val = v;
    }

   protected:
    mutable double m_max, m_min;
    double m_val;
    mutable int m_interval;
};

typedef TRange<1> Range;
typedef TRange<1> Range1;
typedef TRange<2> Range2;
typedef TRange<3> Range3;

}
