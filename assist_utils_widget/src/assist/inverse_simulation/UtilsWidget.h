#pragma once

#include <assist/utils/data/Button.h>
#include <assist/utils/data/PointSelector.h>
#include <assist/visual/widget/WidgetData.h>

namespace assist::utils {

class ButtonWidget : public visual::WidgetData {
public:


    ButtonWidget(core::BaseDataContainer::WPtr d)
    : WidgetData(d) {}

    unsigned getMinimumHeight() { return 5; }

    void draw(float /*width*/, float /*height*/) {
        const Button * data = getValue<Button>();
        if (!data) return;

        if(ImGui::Button(data->getName().data())) {
            endEdit();  //used to trigger a modification event
        }

    }

};

class PointSelectorWidget : public visual::WidgetData {
public:

    PointSelectorWidget(core::BaseDataContainer::WPtr d)
    : WidgetData(d) {}

    void draw(float /*w*/, float /*h*/) {
        const PointSelector * d = getValue<PointSelector>();
        if (!d) return;

        const PointSelector & data = *d;

        int size = data.size();
        if (ImGui::InputInt("size", &size)) {
            if (PointSelector * point = beginEdit<PointSelector>()) {
//                joints->resize(size);
                endEdit();
            }
        }

        m_name.resize(data.size());

        for (unsigned i=0;i<data.size();i++) {
            float v = data[i];
            m_name[i] = std::string("Point") + std::to_string(i);
            if (ImGui::SliderFloat(m_name[i].c_str(), &v, -1000,1000)) {
                if (auto point = beginEdit<PointSelector>()) {
                    (*point)[i] = v;
                    endEdit();
                }
            }
        }
    }

protected:
    std::vector<std::string> m_name;
};

}
