#pragma once

#include <QMenuBar>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QMainWindow>
#include <QUuid>
//#include <QLibrary>
#include <QApplication>
#include <sofaPort/FlowView.h>
#include <filesystem>
#include <unistd.h>
#include <dlfcn.h>
#include <extlibs/tinyxml/tinyxml.h>
#include <sofa/type/Mat.h>
#include <fstream>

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

        load_plugin_filename(fileName.toStdString());
    }

    std::string getApplicationDirPath() {
        /// Get the full path of the current process. The given filename should be the value of argv[0].
        char path[1024];
        memset(path,0,sizeof(path));
        if (readlink("/proc/self/exe",path,sizeof(path)-1) == -1)
          std::cerr <<"Error: can't read the contents of the link." << std::endl;
        if (path[0])
            return std::filesystem::weakly_canonical(std::string(path)+"/../../");
        else
            std::cout << "ERROR: can't get current process path..." << std::endl;
        return "";
    }

    bool load_plugin_filename(std::string fileName) {
        std::string absolute;
        std::string relative;
        if (std::filesystem::path(fileName).is_absolute()) {
            relative = std::filesystem::relative(fileName,getApplicationDirPath());
            absolute = fileName;
        } else {
            relative = fileName;
            absolute = getApplicationDirPath() + fileName;
        }

        void * handle = dlopen(absolute.c_str(), RTLD_NOW |RTLD_NOLOAD);
        if (handle != NULL) return false;//library already loaded

        handle = dlopen(absolute.c_str(), RTLD_GLOBAL|RTLD_NOW);
        if (handle == NULL) {
            std::cerr << "ERROR loading " << absolute << std::endl;
            std::cerr << dlerror() << std::endl;
            return false;
        }

        m_plugins.push_back(relative.c_str());
        QAction * plugin = new QAction(relative.c_str(), m_pluginMenu);
        m_pluginMenu->addAction(plugin);
        return true;

//        QLibrary loader;
//        loader.setFileName(absolute.c_str());
//        if (loader.isLibrary(absolute.c_str())) {
//            if (! loader.load()) std::cerr << loader.errorString().toStdString() << std::endl;
//            else {
////                QString relativePath = binPath.relativeFilePath(absolute.c_str());

//                m_plugins.push_back(relative.c_str());
//                QAction * plugin = new QAction(relative.c_str(), m_pluginMenu);
//                m_pluginMenu->addAction(plugin);
//            }
//        } else {
//            std::cerr << "FILE IS NOT A LIBRARY" << std::endl;
//        }
    }

    void loadFromMemory(std::string filename) {
        m_view->clearScene();

        TiXmlDocument doc;
        if (!doc.LoadFile(filename)) {
            std::cout << "can not parse xml " << filename << std::endl;
            return;
        }

        TiXmlElement* rootElement =  doc.RootElement ();

        type::Mat3x3 M;
        std::istringstream is_M(rootElement->Attribute("transform"));
        is_M >> M;

        type::Vec4d N;
        std::istringstream is_N(rootElement->Attribute("rect"));
        is_N >> N;

        m_view->setTransform(QTransform(M[0][0],M[0][1],M[0][2],
                                        M[1][0],M[1][1],M[1][2],
                                        M[2][0],M[2][1],M[2][2]));
        m_view->setSceneRect(QRectF(N[0],N[1],N[2],N[3]));

        //load plugins
        for (TiXmlElement * e = rootElement->FirstChildElement(); e != NULL; e = e->NextSiblingElement() ) {
            // get the name attribute of student
            if (std::string(e->Value()) == std::string("Plugin")) {
                load_plugin_filename(e->Attribute("name"));
            }
        }

        //load components
        std::map<std::string,QDataWidget*> mapUid;
        for (TiXmlElement * e = rootElement->FirstChildElement(); e != NULL; e = e->NextSiblingElement() ) {
            if (std::string(e->Value()) == std::string("Component")) {
                sofa::core::objectmodel::BaseObjectDescription arg;
                arg.className = e->Attribute("type");
                arg.templateName = e->Attribute("template");

                std::map<std::string,std::string> nameToId;
                for (TiXmlElement * d = e->FirstChildElement(); d != NULL; d = d->NextSiblingElement() ) {
                    if (std::string(d->Value()) != std::string("Data")) {
                        std::cerr << "Error I should read a Data as child of component" << std::endl;
                        continue;
                    }

                    std::string name = d->Attribute("name");
                    std::string value = d->Attribute("value");
                    std::string id = d->Attribute("id");

                    arg.setAttribute(name,value);
                    nameToId[name]=id;
                }

                Component * component = m_view->createObject(arg);
                if (component == NULL) continue;

                type::Vector4 rect;
                std::istringstream is(e->Attribute("rect"));
                is >> rect;

                component->setPos(rect[0],rect[1]);
                component->resize(rect[2],rect[3]);

//                    for (unsigned i=0;i<component->getObject()->getDataFields().size();i++) {
                for (unsigned i=0;i<component->getDataWidgets().size();i++) {
                    QDataWidget * d = component->getDataWidgets()[i];
//                        core::objectmodel::BaseData * d = component->getObject()->getDataFields()[i];
                    std::string id = nameToId[d->getData()->getName()];
                    mapUid[id] = d;
                }
            }
        }


        //load connections
        for (TiXmlElement * e = rootElement->FirstChildElement(); e != NULL; e = e->NextSiblingElement() ) {
            if (std::string(e->Value()) == std::string("Connection")) {
                if (std::string(e->Attribute("in")).empty()) {
                    std::cerr << "Connection must specify input id " << std::endl;
                    continue;
                }

                if (std::string(e->Attribute("out")).empty()) {
                    std::cerr << "Connection must specify input id " << std::endl;
                    continue;
                }

                auto itIn = mapUid.find(e->Attribute("in"));
                auto itOut = mapUid.find(e->Attribute("out"));

                if (itIn == mapUid.end()) {
                    std::cerr << "Cannot find datawidget with input " << e->Attribute("in") << std::endl;
                    continue;
                }

                if (itOut == mapUid.end()) {
                    std::cerr << "Cannot find datawidget with output " << e->Attribute("out") << std::endl;
                    continue;
                }

                DataPortInfo dpin(itIn->second,PORT_IN);
                DataPortInfo dpout(itOut->second,PORT_OUT);

                m_view->createConnection(dpin,dpout);
            }
        }

        //load status
        for (TiXmlElement * e = rootElement->FirstChildElement(); e != NULL; e = e->NextSiblingElement() ) {
            if (std::string(e->Value()) == "Hide") {
                if (std::string(e->Attribute("id")).empty()) {
                    std::cerr << "You must specify the id of the data to Hide" << std::endl;
                    continue;
                }

                auto itDw = mapUid.find(e->Attribute("id"));

                if (itDw == mapUid.end()) {
                    std::cerr << "Cannot find datawidget with id " << e->Attribute("id") << std::endl;
                    continue;
                }

                itDw->second->setStatus(HIDDEN);
            } else if (std::string(e->Value()) == "Export") {
                if (std::string(e->Attribute("id")).empty()) {
                    std::cerr << "You must specify the id of the data to Export" << std::endl;
                    continue;
                }

                auto itDw = mapUid.find(e->Attribute("id"));

                if (itDw == mapUid.end()) {
                    std::cerr << "Cannot find datawidget with id " << e->Attribute("id") << std::endl;
                    continue;
                }

                itDw->second->setStatus(VISIBLE);
            }
        }
    }

    void saveToMemory(std::string filename) const {
        TiXmlDocument doc;
        TiXmlDeclaration * decl = new TiXmlDeclaration( "1.0", "", "" );

        TiXmlElement * root = new TiXmlElement( "Root" );


        //plugins
        for (unsigned i=0;i<m_plugins.size();i++) {
            TiXmlElement * plugin = new TiXmlElement( "Plugin" );
            plugin->SetAttribute("name", m_plugins[i].c_str());
            root->LinkEndChild( plugin );
        }

        //First we export component in order to generate uid for connections
        for (QGraphicsItem * item : m_view->scene()->items()) {
            if (Component * component = dynamic_cast<Component *>(item)) {

//                TiXmlElement * components = new TiXmlElement( "Components" );
                TiXmlElement * c_xml = new TiXmlElement( "Component");
                c_xml->SetAttribute("type", component->getObject()->getClassName().c_str());
                c_xml->SetAttribute("template", component->getObject()->getTemplateName().c_str());

                type::Vec4d T(component->pos().x(),component->pos().y(),component->getWidth(),component->getHeight());
                std::stringstream ss_T;
                ss_T << T;
                c_xml->SetAttribute("rect", ss_T.str());

                for (unsigned i=0;i<component->getDataWidgets().size();i++) {
                    const QDataWidget * dw = component->getDataWidgets()[i];

                    TiXmlElement * d_xml = new TiXmlElement( "Data" );
                    d_xml->SetAttribute("name", dw->getData()->getName().c_str());
                    d_xml->SetAttribute("value", dw->getData()->getValueString().c_str());
                    d_xml->SetAttribute("id", std::to_string((long)dw->getData()).c_str());

                    c_xml->LinkEndChild(d_xml);
                }

                root->LinkEndChild(c_xml);
            }
        }

        for (QGraphicsItem * item : m_view->scene()->items()) {
            if (Connection * connection = dynamic_cast<Connection *>(item)) {
                TiXmlElement * l_xml = new TiXmlElement( "Connection" );
                l_xml->SetAttribute("in",std::to_string((long)connection->getInput()->getData()));
                l_xml->SetAttribute("out",std::to_string((long)connection->getOutput()->getData()));
                root->LinkEndChild( l_xml );
            }
        }


        //Save Status of data in the gui
        for (QGraphicsItem * item : m_view->scene()->items()) {
            if (Component * component = dynamic_cast<Component *>(item)) {
                for (unsigned i=0;i<component->getDataWidgets().size();i++) {
                    const QDataWidget * dw = component->getDataWidgets()[i];

                    if (dw->getStatus()==HIDDEN) {
                        TiXmlElement * h_xml = new TiXmlElement( "Hide" );
                        h_xml->SetAttribute("id",std::to_string((long)dw->getData()));
                        root->LinkEndChild(h_xml);
                    } else if (dw->getStatus()==VISIBLE) {
                        TiXmlElement * h_xml = new TiXmlElement( "Export" );
                        h_xml->SetAttribute("id",std::to_string((long)dw->getData()));
                        root->LinkEndChild(h_xml);
                    }

                }
            }
        }

        QTransform T = m_view->transform();
        QRectF R = m_view->sceneRect();

        type::Mat3x3 M(type::Mat3x3::Line(T.m11(),T.m12(),T.m13()),
                       type::Mat3x3::Line(T.m21(),T.m22(),T.m23()),
                       type::Mat3x3::Line(T.m31(),T.m32(),T.m33()));

        std::stringstream ss_M;
        ss_M << M;
        root->SetAttribute("transform",ss_M.str());

        type::Vec4d N(R.x(),R.y(),R.width(),R.height());
        std::stringstream ss_N;
        ss_N << N;
        root->SetAttribute("rect",ss_N.str());

        doc.LinkEndChild( decl );
        doc.LinkEndChild( root );
        doc.SaveFile( filename.c_str() );
   }

    void load() {
        QString fileName = QFileDialog::getOpenFileName(nullptr,
                                         "Open Scene",
                                         QDir::currentPath(),
                                         "Flow Files (*.flow)");


//        QFile file(fileName);
//        if (!file.open(QIODevice::ReadOnly)) {
//            std::cerr << "Cannot open file " << fileName.toStdString() << std::endl;
//            return;
//        }

        loadFromMemory(fileName.toStdString());
    }

    void save() {
        QString fileName = QFileDialog::getSaveFileName(nullptr,
                                         "Open Flow Scene",
                                         QDir::currentPath(),
                                         "Flow Files (*.flow)");


//        QFile file(fileName);
//        if (! file.open(QIODevice::WriteOnly)) {
//            std::cerr << "Cannot open file " << fileName.toStdString() << std::endl;
//            return;
//        }

        saveToMemory(fileName.toStdString());
    }

private:
    QMenu * m_pluginMenu;
    std::vector<std::string> m_plugins;
    FlowView * m_view;
};

}
