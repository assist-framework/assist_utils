#pragma once
#include <assist/core/model/Base.h>
#include <assist/core/model/links/DataLinks.h>

namespace assist::utils{

class Button
{
public:
    Button(){};

    Button(std::string name)
    {
        setName(name);
    };

    void setName(std::string new_name)
    {
        m_name = new_name;
    }

    std::string getName() const
    {
        return m_name;
    }

    friend inline std::istream& operator >> ( std::istream& in, Button & )
    { return in; }

    friend inline std::ostream& operator << (std::ostream& out, const Button & )
    { return out; }
private:
    std::string m_name = "Button";

};

}

