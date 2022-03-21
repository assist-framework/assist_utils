#pragma once

#include <ros2_utils/RangeData.h>
#include <sofa/gui/qt/DataWidget.h>
#include <QLabel>
#include <QSlider>

namespace ros2::utils {

template<int C>
class QTrackBarWidget : public QWidget {
//    Q_OBJECT //Cannot declare a Q_OBJECT as the object is template
public:
    typedef sofa::Data<TRange<C> > MyData;

    QTrackBarWidget(sofa::gui::qt::DataWidget * parent,const MyData & /*data*/) : QWidget(parent) {
        setLayout(new QHBoxLayout(this));
        for (unsigned i=0;i<C;i++) {
            QWidget * slidersNamed = new QWidget(this);
            slidersNamed->setLayout(new QVBoxLayout());

            QLabel * label = new QLabel(QString::number(i), slidersNamed);
            label->setAlignment(Qt::AlignHCenter);
            slidersNamed->layout()->addWidget(label);
            m_labels.push_back(label);

            QSlider * slider = new QSlider( Qt::Horizontal, this);
            slider->setTickInterval(1);
            slider->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
            QObject::connect(slider , &QSlider::valueChanged, parent, &sofa::gui::qt::DataWidget::setWidgetDirty);
            QObject::connect(slider , &QSlider::sliderReleased, parent, &sofa::gui::qt::DataWidget::setWidgetDirty);

            m_slider.push_back(slider);
            slidersNamed->layout()->addWidget(slider);

            layout()->addWidget(slidersNamed);

            parent->setFixedSize(300,70);
        }
    }

    void readFromData(const MyData & data) {
        const TRange<C> & t = data.getValue();

        for (unsigned i=0;i<C;i++) {
            m_labels[i]->setText(QString::number(t[i]));

            double ntics = t.max() * t.interval() - t.min();

            double val = ntics * (t[i] - t.min()) / (t.max() - t.min());

            m_slider[i]->setRange(0,ntics);
            m_slider[i]->setSliderPosition(val);
        }
    }

    void writeToData(MyData & data) {
        TRange<C> & t = *data.beginEdit();
        for (unsigned i=0;i<C;i++) {
            double v = m_slider[i]->value();

            double ntics = t.max() * t.interval() - t.min();
            double val = ((double)v/ntics) * (t.max() - t.min()) + t.min();
            t.setVal(i,val);

            m_labels[i]->setText(QString::number(t[i]));
        }

        data.endEdit();
    }

private:
    std::vector<QLabel * > m_labels;
    std::vector<QSlider * > m_slider;
};

}
