#pragma once

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <sofa/core/objectmodel/BaseData.h>
#include <sofa/gui/qt/DataWidget.h>
#include <QtCore/QObject>
#include <QtWidgets/QLineEdit>
#include <iostream>
#include <sofa/core/objectmodel/BaseObject.h>
#include <QGroupBox>
#include <QLabel>
#include <QFormLayout>
#include <QTableView>
#include <QDialog>
#include <QCheckBox>
#include <map>
#include <qfiledialog.h>
#include <QPushButton>
#include <QFileIconProvider>
#include <QVector>
#include <sofa/core/ObjectFactory.h>
#include <sofa/gui/qt/GenericWidget.h>
#include <QStandardItemModel>
#include <sofa/core/objectmodel/DataFileName.h>
#include <sofa/type/vector.h>

namespace sofa {

namespace gui {

namespace qt {

class QtDataBoxEdit : public QCheckBox {
      Q_OBJECT
public:

    QtDataBoxEdit(sofa::gui::qt::DataWidget* parent,const sofa::core::objectmodel::Data<bool> & /*data*/) : QCheckBox(parent) {
        setPalette(Qt::white);
        setFixedHeight(30);
        QObject::connect(this, &QCheckBox::toggled, parent, &sofa::gui::qt::DataWidget::setWidgetDirty);
    }

    void readFromData(const Data<bool>& data) {
        setChecked(data.getValue());
    }

    void writeToData(Data<bool>& data) {
        data.setValue(isChecked());
    }
};

class QDataFilename : public QWidget {
    Q_OBJECT
public:
    QDataFilename(sofa::gui::qt::DataWidget* parent, const sofa::core::objectmodel::DataFileName & /*data*/) : QWidget(parent) {
        QHBoxLayout * layout = new QHBoxLayout();

        m_edit = new QLineEdit();
        m_edit->setPalette(Qt::white);

        m_button = new QPushButton();
        QFileIconProvider icon;
        m_button->setIcon(icon.icon(QFileIconProvider::Folder));

        layout->addWidget(m_edit);
        layout->addWidget(m_button);

        this->setLayout(layout);

        QObject::connect(m_edit, &QLineEdit::textChanged, parent, &sofa::gui::qt::DataWidget::setWidgetDirty);
        QObject::connect(m_button, &QPushButton::clicked, this, &QDataFilename::open);

        setFixedHeight(30);
    }

    void readFromData(const sofa::core::objectmodel::DataFileName& data) {
        m_edit->setText(QString(data.getFullPath().c_str()));
    }

    void writeToData(sofa::core::objectmodel::DataFileName& data) {
        data.setValue(m_edit->text().toStdString());
    }

public slots:
    void open() {
        std::string startdir = helper::system::DataRepository.getParentDirectory(m_edit->text().toStdString());

        QString fileName =
          QFileDialog::getOpenFileName(nullptr,
                                       tr("Open Lib Scene"),
                                       QString(startdir.c_str()),
                                       tr("Files (*)"));

        if (!QFileInfo::exists(fileName))
            return;

        m_edit->setText(fileName);
    }

private:
    QLineEdit * m_edit;
    QPushButton * m_button;
};

template<int C,class T>
class QDataVecVector : public QTableView {
//    Q_OBJECT
public:
    QDataVecVector(sofa::gui::qt::DataWidget* parent,const Data<type::vector<type::Vec<C,T> > > & /*data*/) : QTableView(parent) {
        m_model = NULL;
    }

    void readFromData(const Data<type::vector<type::Vec<C,T> > > & data) {
        const type::vector<type::Vec<C,T> > & vec = data.getValue();

        if (m_model == NULL || m_model->columnCount() != C || m_model->rowCount() != (int) vec.size()) {
            if (m_model) delete m_model;

            m_model = new QStandardItemModel((unsigned) vec.size(),C,this);

            for (unsigned i = 0; i < vec.size(); ++i)
                for (int j = 0; j < C; ++j)
                    m_model->setItem(i,j,new QStandardItem());

            setModel(m_model);
        }

        for (unsigned i = 0; i < vec.size(); ++i) {
            for (int j = 0; j < C; ++j) {
                m_model->item(i,j)->setText(QString::number(vec[i][j]));
            }
        }
    }

    void writeToData(Data<type::vector<type::Vec<C,T> > > & /*data*/) {}

private:
    QStandardItemModel * m_model;
};

}

}

}
