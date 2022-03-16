#pragma once

#include <sofa/type/Vec.h>
#include <sofa/type/Quat.h>
#include <sofaPort/FlowView.h>
#include <GL/glew.h>
#include <GL/glu.h>
#include <QtOpenGL>
#include <sofa/type/BoundingBox.h>

namespace sofa::sofaPort {

class QGLRendering : public QGLWidget {
    Q_OBJECT
public :
    typedef type::Vec<4,double> TColor;

    QGLRendering(QGLFormat &f, FlowView *view, QMainWindow * mw)
    : QGLWidget(f, mw)
    , m_view(view) {
        m_background_color = TColor(0.0f, 0.0f, 0.0f, 0.0f);

        setAutoBufferSwap(true);

        setMinimumHeight(100);

        initializeGL();

        m_timer_draw = new QTimer(this);
        connect(m_timer_draw,&QTimer::timeout,[=] () { paintGL(); });

        m_timer_draw->start(20);
    }

    void initializeGL() {
        glewInit();

        glEnableClientState(GL_VERTEX_ARRAY);

        glMatrixMode   ( GL_MODELVIEW );  // Select The Model View Matrix
        glLoadIdentity ( );    // Reset The Model View Matrix

        glClearColor ( m_background_color[0], m_background_color[1], m_background_color[2], m_background_color[3] );

        m_mouse_x = 0;
        m_mouse_y = 0;
        m_camera_mode = 0;
        m_norm = 0.0;

        light_ambient = TColor(0.2, 0.2, 0.2, 1.0);
        light0_color = TColor(0.75, 0.75, 0.9, 1.0);
        light1_color = TColor(0.4, 0.4 ,0.4 ,1.0);

        computeBBox();

        double simulation_size = m_bbox.norm();

        type::Vector3 simulation_center = type::Vector3(m_bbox.minBBoxPtr()[0] + m_bbox.maxBBoxPtr()[0],
                                                        m_bbox.minBBoxPtr()[1] + m_bbox.maxBBoxPtr()[1],
                                                        m_bbox.minBBoxPtr()[2] + m_bbox.maxBBoxPtr()[2]) * 0.5;

        light0_position = simulation_center + type::Vector3(0.0,2.0,0.0)*simulation_size;
        light1_position = simulation_center + type::Vector3(3.0,-0.5,-1.0)*simulation_size;

        glDepthFunc(GL_LEQUAL);
        glClearDepth(1);
        glEnable(GL_DEPTH_TEST);
        //glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
        glEnable(GL_LINE_SMOOTH);
        glEnable(GL_POINT_SMOOTH);


        GLfloat    vzero[4] = {0, 0, 0, 0};
        GLfloat    vone[4] = {1, 1, 1, 1};

        GLfloat    light_ambient_ptr[4] = {(GLfloat) light_ambient[0],(GLfloat)  light_ambient[1],(GLfloat)  light_ambient[2],(GLfloat) light_ambient[3]};
        GLfloat    light0_color_ptr[4] = {(GLfloat) light0_color[0],(GLfloat)  light0_color[1],(GLfloat)  light0_color[2],(GLfloat) light0_color[3]};
        GLfloat    light0_position_ptr[4] = {(GLfloat) light0_position[0],(GLfloat)  light0_position[1],(GLfloat)  light0_position[2],(GLfloat) 1.0};

        GLfloat    light1_color_ptr[4] = {(GLfloat) light1_color[0],(GLfloat)  light1_color[1],(GLfloat)  light1_color[2],(GLfloat) light1_color[3]};
        GLfloat    light1_position_ptr[4] = {(GLfloat) light1_position[0],(GLfloat)  light1_position[1],(GLfloat)  light1_position[2],(GLfloat) 1.0};

        // Set light model
        glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_FALSE);
        glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_FALSE);
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, light_ambient_ptr);

        // Setup 'light 0'
        glEnable(GL_LIGHT0);
        glLightfv(GL_LIGHT0, GL_AMBIENT, vzero);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, light0_color_ptr);
        glLightfv(GL_LIGHT0, GL_SPECULAR, light0_color_ptr);
        glLightfv(GL_LIGHT0, GL_POSITION, light0_position_ptr);

        // Setup 'light 1'
        glEnable(GL_LIGHT1);
        glLightfv(GL_LIGHT1, GL_AMBIENT, vzero);
        glLightfv(GL_LIGHT1, GL_DIFFUSE, light1_color_ptr);
        glLightfv(GL_LIGHT1, GL_SPECULAR, light1_color_ptr);
        glLightfv(GL_LIGHT1, GL_POSITION, light1_position_ptr);

        // Enable color tracking
        glMaterialfv(GL_FRONT, GL_AMBIENT, vone);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, vone);
        glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
        glEnable(GL_COLOR_MATERIAL);
        glShadeModel(GL_SMOOTH);

        // disable specular
        //glMaterialfv(GL_FRONT, GL_SPECULAR, vzero);
        glMaterialfv(GL_FRONT, GL_SPECULAR, vone);
        glMateriali(GL_FRONT, GL_SHININESS, 100);

        glEnableClientState(GL_VERTEX_ARRAY);
        //glDisableClientState(GL_NORMAL_ARRAY);
    }

    void reinit() {
        resizeGL(width(),height());
    }

    void resizeGL(int w, int h) {
        double simulation_size = m_bbox.norm();

        glViewport(0, 0, w, h);
        glMatrixMode   ( GL_PROJECTION );  // Select The Projection Matrix
        glLoadIdentity ( );                // Reset The Projection Matrix
        gluPerspective ( 40, (GLdouble)w / (GLdouble)h, 0.001*simulation_size, 100.0*simulation_size );
        glMatrixMode   ( GL_MODELVIEW );  // Select The Model View Matrix
    }

    void paintGL() {
        glClear ( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

        GLfloat    light0_position_ptr[4] = {(GLfloat) light0_position[0],(GLfloat)  light0_position[1],(GLfloat)  light0_position[2],(GLfloat) 1.0};
        GLfloat    light1_position_ptr[4] = {(GLfloat) light1_position[0],(GLfloat)  light1_position[1],(GLfloat)  light1_position[2],(GLfloat) 1.0};

        glLightfv(GL_LIGHT0, GL_POSITION, light0_position_ptr);
        glLightfv(GL_LIGHT1, GL_POSITION, light1_position_ptr);

        computeBBox();

        std::cout << m_bbox.norm() << std::endl;

        type::Vector3 Y=m_orientation.rotate(type::Vector3(0,1,0));
        type::Vector3 Z=m_orientation.rotate(type::Vector3(0,0,-1));

        type::Vector3 camera_position = m_lookAt + Z * m_distance;
        type::Vector3 camera_lookAt = m_lookAt;

        glMatrixMode   ( GL_MODELVIEW );  // Select The Model View Matrix
        glLoadIdentity ( );               // Reset The Model View Matrix
        gluLookAt(camera_position[0], camera_position[1], camera_position[2],
                  camera_lookAt[0], camera_lookAt[1], camera_lookAt[2],
                  Y[0], Y[1], Y[2]);

        for (QGraphicsItem * item : m_view->scene()->items()) {
            if (Component * component = dynamic_cast<Component *>(item)) {
                component->getObject()->draw(&m_visualParam);
            }
        }


    }

    void keyPressEvent(QKeyEvent *e) {
    //    if (m_root == NULL) return;

    //    if (e->modifiers() & Qt::KeyboardModifier::ControlModifier) {
    //        core::objectmodel::KeypressedEvent ev(e->key());
    //        m_root->execute(ev);
    //    } else {
    //        if (m_tool == NULL) return;

    //        int modifier = 0;
    //        if (e->modifiers() & Qt::KeyboardModifier::ShiftModifier) modifier |= SHIFT;
    //        if (e->modifiers() & Qt::KeyboardModifier::AltModifier) modifier |= ALT;

    //        m_tool->keyPressEvent(m_root.get(),modifier, e->key());
    //    }

    //    e->accept();
    }

    void keyReleaseEvent(QKeyEvent *e) {
    //    if (m_root == NULL) return;

    //    if (e->modifiers() & Qt::KeyboardModifier::ControlModifier) {
    //        core::objectmodel::KeyreleasedEvent ev(e->key());
    //        m_root->execute(ev);
    //    } else {
    //        if (m_tool == NULL) return;

    //        int modifier = 0;
    //        if (e->modifiers() & Qt::KeyboardModifier::ShiftModifier) modifier |= SHIFT;
    //        if (e->modifiers() & Qt::KeyboardModifier::AltModifier) modifier |= ALT;

    //        m_tool->keyReleaseEvent(m_root.get(),modifier, e->key());
    //    }

    //    e->accept();
    }

    void mousePressEvent(QMouseEvent *e) {
    //    if (m_root == NULL) return;

    //    sofa::core::objectmodel::MouseEvent::MouseState state = core::objectmodel::MouseEvent::Undef;
    //    if (e->button() == Qt::LeftButton) state = core::objectmodel::MouseEvent::LeftPressed;
    //    else if (e->button() == Qt::RightButton) state = core::objectmodel::MouseEvent::RightPressed;

    //    if (e->modifiers() & Qt::KeyboardModifier::ControlModifier) {
    //        core::objectmodel::MouseEvent mouse(state,e->x(),e->y());
    //        m_root->execute(mouse);
    //    } else {
    //        if (m_tool == NULL) return;

    //        int modifier = 0;
    //        if (e->modifiers() & Qt::KeyboardModifier::ShiftModifier) modifier |= SHIFT;
    //        if (e->modifiers() & Qt::KeyboardModifier::AltModifier) modifier |= ALT;

    //        m_tool->mouseEvent(m_root.get(),modifier, state, e->x(),e->y());
    //    }

    //    e->accept();
    }


    void mouseReleaseEvent(QMouseEvent *e) {
    //    if (m_root == NULL) return;

    //    sofa::core::objectmodel::MouseEvent::MouseState state = core::objectmodel::MouseEvent::Undef;
    //    if (e->button() == Qt::LeftButton) state = core::objectmodel::MouseEvent::LeftReleased;
    //    else if (e->button() == Qt::RightButton) state = core::objectmodel::MouseEvent::RightReleased;

    //    if (e->modifiers() & Qt::KeyboardModifier::ControlModifier) {
    //        core::objectmodel::MouseEvent mouse(state,e->x(),e->y());
    //        m_root->execute(mouse);
    //    } else {
    //        if (m_tool == NULL) return;

    //        int modifier = 0;
    //        if (e->modifiers() & Qt::KeyboardModifier::ShiftModifier) modifier |= SHIFT;
    //        if (e->modifiers() & Qt::KeyboardModifier::AltModifier) modifier |= ALT;

    //        m_tool->mouseEvent(m_root.get(),modifier, state, e->x(),e->y());
    //    }

    //    e->accept();
    }

    void wheelEvent ( QWheelEvent * e ) {
    //    if (m_root == NULL) return;

    //    sofa::core::objectmodel::MouseEvent::MouseState state = core::objectmodel::MouseEvent::WheelMove;

    //    if (e->modifiers() & Qt::KeyboardModifier::ControlModifier) {
    //        core::objectmodel::MouseEvent mouse(state,e->delta(),e->delta());
    //        m_root->execute(mouse);
    //    } else {
    //        if (m_tool == NULL) return;

    //        int modifier = 0;
    //        if (e->modifiers() & Qt::KeyboardModifier::ShiftModifier) modifier |= SHIFT;
    //        if (e->modifiers() & Qt::KeyboardModifier::AltModifier) modifier |= ALT;

    //        m_tool->mouseEvent(m_root.get(),modifier, state, e->delta(),e->delta());
    //    }

    //    e->accept();
    }

    void mouseMoveEvent(QMouseEvent *e) {
    //    if (m_root == NULL) return;

    //    sofa::core::objectmodel::MouseEvent::MouseState state = core::objectmodel::MouseEvent::Move;

    //    if (e->modifiers() & Qt::KeyboardModifier::ControlModifier) {
    //        core::objectmodel::MouseEvent mouse(state,e->x(),e->y());
    //        m_root->execute(mouse);
    //    } else {
    //        if (m_tool == NULL) return;

    //        int modifier = 0;
    //        if (e->modifiers() & Qt::KeyboardModifier::ShiftModifier) modifier |= SHIFT;
    //        if (e->modifiers() & Qt::KeyboardModifier::AltModifier) modifier |= ALT;

    //        m_tool->mouseEvent(m_root.get(),modifier, state, e->x(),e->y());
    //    }

    //    e->accept();
    }

    void computeBBox() {
        type::BoundingBox bbox;

        for (QGraphicsItem * item : m_view->scene()->items()) {
            if (Component * component = dynamic_cast<Component *>(item)) {
                component->getObject()->computeBBox(bbox);
            }
        }

        m_bbox = bbox;
    }

private:
//    core::visual::DrawToolGL m_drawTool;
    core::visual::VisualParams m_visualParam;
    TColor m_background_color;
    QTimer * m_timer_draw;
    FlowView * m_view;

    type::Vector3 light0_position;
    type::Vector3 light1_position;

    TColor light_ambient;
    TColor light0_color;
    TColor light1_color;

    int m_mouse_x;
    int m_mouse_y;

    int m_camera_mode;
    double m_norm;

    type::Vector3 m_lookAt;
    type::Quat m_orientation;
    double m_distance;

    type::BoundingBox m_bbox;

};

}
