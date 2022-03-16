#pragma once

#include <QMenuBar>
#include <QMainWindow>
//#include <QLibrary>
#include <QApplication>
#include <sofaPort/FlowView.h>
#include <filesystem>
#include <unistd.h>
#include <dlfcn.h>
#include <tinyxml/tinyxml.h>
#include <sofa/type/Mat.h>
#include <fstream>
#include <sofa/helper/system/FileRepository.h>
#include <QDockWidget>
#include <sofaPort/QGLRendering.h>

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

        QAction * openglAction = new QAction(QStringLiteral("OpenGL"), this);
        connect(openglAction, &QAction::triggered, this, &MainWindow::showDockWidget);
        addAction(openglAction);


        menuBar()->addAction(saveAction);
        menuBar()->addAction(loadAction);
        menuBar()->addMenu(m_pluginMenu);
        menuBar()->addAction(openglAction);

        setCentralWidget(m_view);

        m_dock = new QDockWidget(this);
//        m_dock->setFeatures(QDockWidget::NoDockWidgetFeatures);

        QGLFormat glFormat(QGL::SampleBuffers);
        glFormat.setSwapInterval(0); // vsync

        m_dock->setWidget(new QGLRendering(glFormat,m_view,this));
        m_dock->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Maximum);
        m_dock->setFeatures(QDockWidget::DockWidgetFloatable | QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetClosable);
        addDockWidget(Qt::BottomDockWidgetArea,m_dock);

        m_dock->resize(800,600);
        m_dock->setFloating(true);

        this->resize(800,600);



//        m_dock->close();
//        setAttribute( Qt::WA_DeleteOnClose );
    }

    void showDockWidget() {
//        if (m_dock!=NULL) {
        m_dock->show();
//            return;
//        }
//        m_dock->setAttribute( Qt::WA_DeleteOnClose );
    }

    void load_plugin() {
        QString fileName = QFileDialog::getOpenFileName(nullptr,
                                         "Open Plugin",
                                         QCoreApplication::applicationDirPath()+"/../",
                                         "Plugin Files (*.so)");


        sofa::helper::system::DataRepository.load_plugin_filename(fileName.toStdString());
    }

    void loadFromMemory(std::string filename) {
        m_view->clearScene();

        TiXmlDocument doc;
        if (!doc.LoadFile(filename)) {
            std::cout << "can not parse xml " << filename << std::endl;
            return;
        }

        TiXmlElement* rootElement =  doc.RootElement ();

        //load plugins
        for (TiXmlElement * e = rootElement->FirstChildElement(); e != NULL; e = e->NextSiblingElement() ) {
            // get the name attribute of student
            if (std::string(e->Value()) == std::string("Plugin")) {
                sofa::helper::system::DataRepository.load_plugin_filename(e->Attribute("name"));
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
            } else if (std::string(e->Value()) == "Scene") {
                type::Mat3x3 M;
                std::istringstream is_M(e->Attribute("transform"));
                is_M >> M;

                type::Vec4d N;
                std::istringstream is_N(e->Attribute("rect"));
                is_N >> N;

                m_view->setTransform(QTransform(M[0][0],M[0][1],M[0][2],
                                                M[1][0],M[1][1],M[1][2],
                                                M[2][0],M[2][1],M[2][2]));
                m_view->setSceneRect(QRectF(N[0],N[1],N[2],N[3]));
            }
        }
    }

    void saveToMemory(std::string filename) const {
        TiXmlDocument doc;
        TiXmlDeclaration * decl = new TiXmlDeclaration( "1.0", "", "" );

        TiXmlElement * root = new TiXmlElement( "Root" );

        //plugins
        for (unsigned i=0;i<sofa::helper::system::DataRepository.getLoadedPlugins().size();i++) {
            TiXmlElement * plugin = new TiXmlElement( "Plugin" );
            plugin->SetAttribute("name", sofa::helper::system::DataRepository.getLoadedPlugins()[i].c_str());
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

        TiXmlElement * s_xml = new TiXmlElement( "Scene" );
        QTransform T = m_view->transform();
        QRectF R = m_view->sceneRect();

        type::Mat3x3 M(type::Mat3x3::Line(T.m11(),T.m12(),T.m13()),
                       type::Mat3x3::Line(T.m21(),T.m22(),T.m23()),
                       type::Mat3x3::Line(T.m31(),T.m32(),T.m33()));

        std::stringstream ss_M;
        ss_M << M;
        s_xml->SetAttribute("transform",ss_M.str());

        type::Vec4d N(R.x(),R.y(),R.width(),R.height());
        std::stringstream ss_N;
        ss_N << N;
        s_xml->SetAttribute("rect",ss_N.str());
        root->LinkEndChild(s_xml);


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
    FlowView * m_view;

    QDockWidget *m_dock;
};

}
