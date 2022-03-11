#pragma once

#include <QMenuBar>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QMainWindow>
#include <QUuid>
#include <QLibrary>
#include <QApplication>
#include <sofaPort/FlowView.h>

namespace sofa::sofaPort {

class MainWindow : public QMainWindow {
    Q_OBJECT
public:

    MainWindow() : QMainWindow() {

        m_view = new FlowView(this);

        QAction * saveAction = new QAction(QStringLiteral("Save"), this);
        saveAction->setShortcut(QKeySequence(tr("Ctrl+s", "Save")));
        connect(saveAction, &QAction::triggered, this, &MainWindow::save);
        addAction(saveAction);

        QAction * loadAction = new QAction(QStringLiteral("Load"), this);
        loadAction->setShortcut(QKeySequence(tr("Ctrl+l", "Load")));
        connect(loadAction, &QAction::triggered, this, &MainWindow::load);
        addAction(loadAction);

        m_pluginMenu = new QMenu(QStringLiteral("Plugin"), this);

        QAction * loadPlugin = new QAction(QStringLiteral("Load Plugin"), m_pluginMenu);
        loadPlugin->setShortcut(QKeySequence(tr("Ctrl+p", "Load Plugin")));
        connect(loadPlugin, &QAction::triggered, this, &MainWindow::load_plugin);
        m_pluginMenu->addAction(loadPlugin);


        menuBar()->addAction(saveAction);
        menuBar()->addAction(loadAction);
        menuBar()->addMenu(m_pluginMenu);

        setCentralWidget(m_view);
    }

    static int createWindow(int argc,char ** argv) {
        QApplication app(argc, argv);
        QCoreApplication::setApplicationName("ros2_cv");

        sofa::sofaPort::MainWindow mainWin;
        mainWin.showNormal();

        std::cout << QCoreApplication::applicationDirPath().toStdString() << std::endl;

        return app.exec();
    }

    void load_plugin() {
        QString fileName = QFileDialog::getOpenFileName(nullptr,
                                         "Open Plugin",
                                         QCoreApplication::applicationDirPath()+"/../",
                                         "Plugin Files (*.so)");


        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly)) {
            std::cerr << "Cannot open file " << fileName.toStdString() << std::endl;
            return;
        }

        load_plugin_filename(fileName);
    }

    void load_plugin_filename(QString fileName) {
        QDir binPath(QCoreApplication::applicationDirPath()+"/../");
        QString searchPath = binPath.absoluteFilePath(fileName);

        QLibrary loader;
        loader.setFileName(searchPath);
        if (loader.isLibrary(searchPath)) {
            if (! loader.load()) std::cerr << loader.errorString().toStdString() << std::endl;
            else {
                QString relativePath = binPath.relativeFilePath(searchPath);

                m_plugins.push_back(relativePath);
                QAction * plugin = new QAction(relativePath, m_pluginMenu);
                m_pluginMenu->addAction(plugin);
            }
        } else {
            std::cerr << "FILE IS NOT A LIBRARY" << std::endl;
        }
    }

    void loadFromMemory(const QByteArray& data) {
        QJsonObject jsonDocument = QJsonDocument::fromJson(data).object();

        m_view->clearScene();

        std::map<std::string, QDataWidget*> mapUid;

        QJsonArray pluginsJsonArray = jsonDocument["Plugins"].toArray();
        for (auto it = pluginsJsonArray.begin();it != pluginsJsonArray.end();it++) {
            load_plugin_filename(it->toString());
        }

        QJsonArray componentsJsonArray = jsonDocument["Components"].toArray();
        for (auto it = componentsJsonArray.begin();it != componentsJsonArray.end();it++) {
            QJsonObject json = it->toObject();

            sofa::core::objectmodel::BaseObjectDescription arg;
            arg.className = json["type"].toString().toStdString();
            arg.templateName = json["template"].toString().toStdString();

            QJsonObject jsondata = json["data"].toObject();
            for (auto itdata=jsondata.begin();itdata!=jsondata.end();itdata++) {
                std::string name = itdata.key().toStdString();
                std::string value = itdata->toObject()["value"].toString().toStdString();
                arg.setAttribute(name,value);
            }

            Component * component = m_view->createObject(arg);
            if (component == NULL) continue;


            for (auto itdata=jsondata.begin();itdata!=jsondata.end();itdata++) {
                DataStatus status = (DataStatus ) itdata->toObject()["status"].toInt();
                std::string uid = itdata->toObject()["id"].toString().toStdString();

                std::string name = itdata.key().toStdString();
                for (unsigned i=0;i<component->getDataWidgets().size();i++) {
                    QDataWidget * dw = component->getDataWidgets()[i];

                    if (dw->getData()->getName() == name) {
                        dw->setStatus(status);
                        mapUid[uid] = dw;
                        break;
                    }
                }
            }

            component->setPos(json["x"].toDouble(),json["y"].toDouble());
            component->resize(json["w"].toDouble(),json["h"].toDouble());
        }


        QJsonArray connectionsJsonArray = jsonDocument["Connections"].toArray();
        for (auto it = connectionsJsonArray.begin();it != connectionsJsonArray.end();it++) {
            QJsonObject json = it->toObject();

            auto itIn = mapUid.find(json["input"].toString().toStdString());
            auto itOut = mapUid.find(json["output"].toString().toStdString());

            if (itIn == mapUid.end()) {
                std::cerr << "Cannot find datawidget with input " << json["input"].toString().toStdString() << std::endl;
                continue;
            }

            if (itOut == mapUid.end()) {
                std::cerr << "Cannot find datawidget with output " << json["output"].toString().toStdString() << std::endl;
                continue;
            }

            DataPortInfo dpin(itIn->second,PORT_IN);
            DataPortInfo dpout(itOut->second,PORT_OUT);

            m_view->createConnection(dpin,dpout);
        }

        QJsonObject viewJson = jsonDocument["View"].toObject();
        QTransform T(viewJson["m11"].toDouble(),viewJson["m12"].toDouble(),viewJson["m13"].toDouble(),
                     viewJson["m21"].toDouble(),viewJson["m22"].toDouble(),viewJson["m23"].toDouble(),
                     viewJson["m31"].toDouble(),viewJson["m32"].toDouble(),viewJson["m33"].toDouble());
        QRectF R(viewJson["rx"].toDouble(),viewJson["ry"].toDouble(),viewJson["rw"].toDouble(),viewJson["rh"].toDouble());

        m_view->setSceneRect(R);
        m_view->setTransform(T);
    }



    QByteArray saveToMemory() const {
        QJsonObject sceneJson;

        QJsonArray componentsJsonArray;


        std::map<const QDataWidget*,QUuid> dataUids;

        //First we export component in order to generate uid for connections
        for (QGraphicsItem * item : m_view->scene()->items()) {
            if (Component * component = dynamic_cast<Component *>(item)) {
                QJsonObject component_json;

                component_json["type"] = QString(component->getObject()->getClassName().c_str());
                component_json["template"] = QString(component->getObject()->getTemplateName().c_str());

                component_json["x"] = component->pos().x();
                component_json["y"] = component->pos().y();

                component_json["w"] = component->getWidth();
                component_json["h"] = component->getHeight();

                QJsonObject datasJson;
                for (unsigned i=0;i<component->getDataWidgets().size();i++) {
                    const QDataWidget * dw = component->getDataWidgets()[i];
                    QUuid id = QUuid::createUuid();
                    dataUids[dw] = id;//store uid in local map for connection save

                    QJsonObject dataJson;
                    dataJson["value"] = QString(dw->getData()->getValueString().c_str());
                    dataJson["status"] = (int) dw->getStatus();
                    dataJson["id"] = id.toString();

                    datasJson[dw->getData()->getName().c_str()] = dataJson;
                }
                component_json["data"] = datasJson;

                componentsJsonArray.append(component_json);
            }
        }

        QJsonArray connectionsJsonArray;
        for (QGraphicsItem * item : m_view->scene()->items()) {
            if (Connection * connection = dynamic_cast<Connection *>(item)) {
                QJsonObject connection_json;

                connection_json["input"] = dataUids[connection->getInput()].toString();
                connection_json["output"] = dataUids[connection->getOutput()].toString();

                connectionsJsonArray.append(connection_json);
            }
        }

        sceneJson["Components"] = componentsJsonArray;
        sceneJson["Connections"] = connectionsJsonArray;

        QTransform T = m_view->transform();
        QRectF R = m_view->sceneRect();

        QJsonObject view_json;
        view_json["m11"] = T.m11();view_json["m12"] = T.m12();view_json["m13"] = T.m13();
        view_json["m21"] = T.m21();view_json["m22"] = T.m22();view_json["m23"] = T.m23();
        view_json["m31"] = T.m31();view_json["m32"] = T.m32();view_json["m33"] = T.m33();

        view_json["rx"] = R.x();
        view_json["ry"] = R.y();
        view_json["rw"] = R.width();
        view_json["rh"] = R.height();

        sceneJson["View"] = view_json;



        QJsonArray pluginsJsonArray;
        for (unsigned i=0;i<m_plugins.size();i++) {
            pluginsJsonArray.append(m_plugins[i]);
        }
        sceneJson["Plugins"] = pluginsJsonArray;

        QJsonDocument document(sceneJson);
        return document.toJson();
    }

    void load() {
        QString fileName = QFileDialog::getOpenFileName(nullptr,
                                         "Open Scene",
                                         QDir::currentPath(),
                                         "Flow Files (*.flow)");


        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly)) {
            std::cerr << "Cannot open file " << fileName.toStdString() << std::endl;
            return;
        }

        loadFromMemory(file.readAll());
    }

    void save() {
        QString fileName = QFileDialog::getSaveFileName(nullptr,
                                         "Open Flow Scene",
                                         QDir::currentPath(),
                                         "Flow Files (*.flow)");


        QFile file(fileName);
        if (! file.open(QIODevice::WriteOnly)) {
            std::cerr << "Cannot open file " << fileName.toStdString() << std::endl;
            return;
        }

        file.write(saveToMemory());
    }

private:
    QMenu * m_pluginMenu;
    std::vector<QString> m_plugins;
    FlowView * m_view;
};

}
