#pragma once
#include <assist/core/model/Base.h>
#include <assist/core/model/links/DataLinks.h>

namespace assist::utils{

class BaseButton {
public:

    static const char * getDescription() {
        return "BaseButton to test cast inheritance";
    }

    virtual std::string getName() const {
        return "BaseButton";
    }

    friend inline std::istream& operator >> ( std::istream& in, BaseButton & ) {
        return in;
    }

    friend inline std::ostream& operator << (std::ostream& out, const BaseButton & ) {
        return out;
    }
};

class Button : public BaseButton {
public:

    static const char * getDescription() {
        return R"(* The `Button` class provides a simple utility object identified by a
                        * customizable name. It offers basic setters and getters for the button’s
                        * label, and defines minimal stream operators for integration within the
                        * framework’s data handling system.)";
    }

    Button() {
        m_name = "Button";
    }

    void setName(std::string new_name)
    {
        m_name = new_name;
    }

    std::string getName() const override {
        return m_name;
    }

private:
    std::string m_name;

};

}

