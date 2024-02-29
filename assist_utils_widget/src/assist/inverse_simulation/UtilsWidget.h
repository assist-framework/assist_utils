#pragma once

#include <assist/utils/data/Button.h>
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


}
