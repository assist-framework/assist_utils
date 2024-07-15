#pragma once

#include <assist/utils/data/Button.h>
#include <assist/utils/data/PointSelector.h>
#include <assist/visual/widget/WidgetData.h>

namespace assist::utils {

class ButtonWidget : public visual::TBaseWidgetData<Button> {
public:


    ButtonWidget(core::Base::SPtr d)
    : TBaseWidgetData<Button>(d) {}

    unsigned getMinimumHeight() { return 5; }

    void draw(float /*width*/, float /*height*/) {
        const Button * data = getValue();
        if (!data) return;

        if(ImGui::Button(data->getName().data())) {
            this->endEdit();  //used to trigger a modification event
        }

    }

};

class PointSelectorWidget : public visual::TBaseWidgetData<PointSelector> {
public:

    PointSelectorWidget(core::Base::SPtr d)
    : TBaseWidgetData<PointSelector>(d) {}

    void draw(float /*w*/, float /*h*/) {
        const PointSelector * d = this->getValue();
        if (!d) return;

        const PointSelector & data = *d;

        int size = data.size();
        if (ImGui::InputInt("size", &size)) {
            if (/*PointSelector * point = */this->beginEdit()) {
//                joints->resize(size);
                this->endEdit();
            }
        }

        m_name.resize(data.size());

        for (unsigned i=0;i<data.size();i++) {
            float v = data[i];
            m_name[i] = std::string("Point") + std::to_string(i);
            if (ImGui::SliderFloat(m_name[i].c_str(), &v, -1000,1000)) {
                if (auto point = this->beginEdit()) {
                    (*point)[i] = v;
                    this->endEdit();
                }
            }
        }
    }

protected:
    std::vector<std::string> m_name;
};


//class RTSchedulerWidget : public visual::BaseWidgetData {
//public:

//    RTSchedulerWidget(core::Base::SPtr d)
//    : BaseWidgetData() {}

//    void draw(float /*w*/, float /*h*/) {
//        ImGui::Text("RTSC");
//    }

//    virtual bool isValid() { return true; }

//    virtual std::string getPathName() const { return ""; }

//protected:
//    core::Base::WPtr m_name;
//};

}
