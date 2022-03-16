#include <sofa/gui/qt/DefaultWidget.h>
#include <sofa/gui/qt/GenericWidget.h>
#include <sofa/gui/qt/SimpleDataWidget.h>
#include <sofa/helper/Factory.h>

namespace sofa {

namespace gui {

namespace qt {

//sofa::helper::Creator<sofa::gui::qt::DataWidgetFactory, GenericDataWidget< Data<std::string>, QtDataEdit> >	DWClass_string("string",true);
sofa::helper::Creator<sofa::gui::qt::DataWidgetFactory, GenericDataWidget< Data<bool>, QtDataBoxEdit > >	DWClass_bool("bool",true);

sofa::helper::Creator<sofa::gui::qt::DataWidgetFactory, GenericDataWidget< Data<type::vector<type::Vec<3,double> > > , QDataVecVector<3, double> > >  DWClass_vector3d("Vector3d",true);
sofa::helper::Creator<sofa::gui::qt::DataWidgetFactory, GenericDataWidget< Data<type::vector<type::Vec<3,unsigned> > > , QDataVecVector<3, unsigned> > >  DWClass_vector3u("Vector3u",true);
sofa::helper::Creator<sofa::gui::qt::DataWidgetFactory, GenericDataWidget< Data<type::vector<type::Vec<4,unsigned> > > , QDataVecVector<4, unsigned> > >  DWClass_vector4u("Vector4u",true);

sofa::helper::Creator<sofa::gui::qt::DataWidgetFactory, GenericDataWidget< sofa::core::objectmodel::DataFileName, QDataFilename> >	DWClass_datafilename("DataFilename",true);

}

}

}
