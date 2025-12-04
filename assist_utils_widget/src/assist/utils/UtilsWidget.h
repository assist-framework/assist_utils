#pragma once

#include <assist/utils/data/Button.h>
#include <assist/visual/widget/WidgetData.h>
#include <math.h>

namespace assist::utils {

class ButtonWidget : public visual::TBaseWidgetData<Button> {
public:

    ButtonWidget(core::ConnectableData<Button> * d)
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

// class PointSelectorWidget : public visual::TBaseWidgetData<PointSelector> {
// public:

//     PointSelectorWidget(core::Base * d)
//     : TBaseWidgetData<PointSelector>(d) {}

//     void draw(float /*w*/, float /*h*/) {
//         const PointSelector * d = this->getValue();
//         if (!d) return;

//         const PointSelector & data = *d;

//         int size = data.size();
//         if (ImGui::InputInt("size", &size)) {
//             if (/*PointSelector * point = */this->beginEdit()) {
// //                joints->resize(size);
//                 this->endEdit();
//             }
//         }

//         m_name.resize(data.size());

//         for (unsigned i=0;i<data.size();i++) {
//             float v = data[i];
//             m_name[i] = std::string("Point") + std::to_string(i);
//             if (ImGui::SliderFloat(m_name[i].c_str(), &v, -1000,1000)) {
//                 if (auto point = this->beginEdit()) {
//                     (*point)[i] = v;
//                     this->endEdit();
//                 }
//             }
//         }
//     }

// protected:
//     std::vector<std::string> m_name;
// };

// class AngleSelectorWidget : public visual::TBaseWidgetData<AngleSelector> {
// public:

//     AngleSelectorWidget(core::Base * d)
//     : TBaseWidgetData<AngleSelector>(d) {}

//     void draw(float /*w*/, float /*h*/) {
//         const AngleSelector * d = this->getValue();
//         if (!d) return;

//         const AngleSelector & data = *d;

//         int size = data.size();
//         if (ImGui::InputInt("size", &size)) {
//             if (this->beginEdit()) {
//                 this->endEdit();
//             }
//         }

//         m_name.resize(data.size());

//         for (unsigned i=0;i<data.size();i++) {
//             float v = data[i];
//             m_name[i] = std::string("Angle") + " " +  std::to_string(i);
//             if (ImGui::SliderFloat(m_name[i].c_str(), &v, -M_PI, M_PI)) {
//                 if (auto point = this->beginEdit()) {
//                     (*point)[i] = v;
//                     this->endEdit();
//                 }
//             }
//         }
//     }

// protected:
//     std::vector<std::string> m_name;
// };

}
