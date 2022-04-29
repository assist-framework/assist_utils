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

    QDataGraph(ros2::flow::qt::DataWidget* parent,const MyData & data) : QCustomPlot(parent) {

        for (int i = 0; i < data.getValue().getData().size(); i++)
            addGraph()->setPen(QPen(color_list[i]));
        setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);

        max_size = 500;
//        QSharedPointer<QCPAxisTicker> ticker(new QCPAxisTicker);
//        ticker->setTickStep(1.0);
//        this->xAxis->setTicker(ticker);
    }

    void readFromData(const MyData & data) {
        m_x.clear();
        m_y.clear();
        m_x.resize(9000);
        m_y.resize(9000);
        for (unsigned j = 0; j < data.getValue().getData().size(); j++)
        {
//            m_x.clear();
//            m_y.clear();
//            m_x.resize((int) data.getValue().getDataLength());
//            m_y.resize((int) data.getValue().getDataLength());

            for (unsigned i=0; i<data.getValue().getData().at(j).size();i++) {
                m_x[i] = data.getValue().getData().at(j)[i].first;
                m_y[i] = data.getValue().getData().at(j)[i].second;
            }
            graph(j)->setData(m_x,m_y);
            graph(j)->rescaleAxes(true);
            xAxis->setRange(1, 500, Qt::AlignLeft);
            replot(QCustomPlot::RefreshPriority::rpQueuedRefresh);
        }
    }

    void writeToData(MyData & /*data*/) {}

private:
    QVector<double> m_x;
    QVector<double> m_y;
    unsigned max_size;
    //color: blue, red,
    std::vector<QColor> color_list ={Qt::red, Qt::green, Qt::blue,
                                     Qt::black, Qt::cyan, Qt::darkMagenta, Qt::yellow};
};

}
