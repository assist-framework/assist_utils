#pragma once

#include <ros2/utils/DataGraph.h>
#include <ros2/flow/qt/DataWidget.h>
#include <QLabel>
#include <QSlider>
#include <ros2/utils/qt/qcustomplot.h>
#include <ros2/flow/Data.h>

namespace ros2::utils::qt {

class QDataGraph : public QCustomPlot {
    Q_OBJECT
public:
    typedef ros2::flow::Data<DataGraph> MyData;

    QDataGraph(ros2::flow::qt::DataWidget* parent,const MyData & /*data*/) : QCustomPlot(parent) {
        addGraph();
        setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    }

    void readFromData(const MyData & data) {
        m_x.resize((int) data.getValue().getData().size());
        m_y.resize((int) data.getValue().getData().size());

        for (unsigned i=0;i<data.getValue().getData().size();i++) {
            m_x[i] = data.getValue().getData()[i].first;
            m_y[i] = data.getValue().getData()[i].second;
        }
        graph(0)->setData(m_x,m_y);
        graph(0)->rescaleAxes();
        replot(QCustomPlot::RefreshPriority::rpQueuedRefresh);
    }

    void writeToData(MyData & /*data*/) {}

private:
    QVector<double> m_x;
    QVector<double> m_y;
};

}
