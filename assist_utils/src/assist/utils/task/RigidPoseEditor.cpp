#include <assist/utils/task/RigidPoseEditor.h>
#include <assist/core/ObjectFactory.h>

#include <cmath>

namespace assist::utils {

RigidPoseEditor::RigidPoseEditor()
    : p_position(_init(Rigid3d{}, "position", "Editable translation and XYZW orientation"))
    , p_translate(_init(Vec3d{}, "translate", "World-space translation increment, consumed once"))
    , p_rotate(_init(Vec3d{}, "rotate", "Local X then Y then Z rotation increments in degrees, consumed once"))
    , d_origin(_init("origin", "Position of the rigid origin"))
    , d_orientation(_init("orientation", "Normalized XYZW quaternion"))
    , d_angle(_init("angle", "Euler orientation in degrees"))
    , d_transform(_init("transform", "Resulting rigid transformation"))
{
    addInputModification({&p_position, &p_translate, &p_rotate});
}

RigidPoseEditor::~RigidPoseEditor()
{
    auto& policy = get_modification_policy();
    policy.delInput(&p_position);
    policy.delInput(&p_translate);
    policy.delInput(&p_rotate);
}

void RigidPoseEditor::on_modification(core::TaskEvent_Modification*) { update(); }
void RigidPoseEditor::on_validation(core::TaskEvent_TaskValidation*) { update(); }

void RigidPoseEditor::update()
{
    if (m_updating) return;
    struct UpdateGuard {
        bool& active;
        explicit UpdateGuard(bool& value) : active(value) { active = true; }
        ~UpdateGuard() { active = false; }
    } guard(m_updating);

    constexpr double radiansPerDegree = 0.017453292519943295769;
    auto pose = p_position.getValue();
    pose.getCenter() += p_translate.getValue();
    const auto rotation = p_rotate.getValue();
    auto& orientation = pose.getOrientation();
    orientation *= Quatd(Vec3d(1, 0, 0), rotation[0] * radiansPerDegree);
    orientation *= Quatd(Vec3d(0, 1, 0), rotation[1] * radiansPerDegree);
    orientation *= Quatd(Vec3d(0, 0, 1), rotation[2] * radiansPerDegree);
    orientation.normalize();

    p_position.beginEdit() = pose;
    p_position.endEdit();
    p_translate.beginEdit() = Vec3d{};
    p_translate.endEdit();
    p_rotate.beginEdit() = Vec3d{};
    p_rotate.endEdit();
    d_origin.setValue(pose.getCenter());
    d_orientation.setValue(orientation);
    d_angle.setValue(orientation.toEulerVector() / radiansPerDegree);
    d_transform.setValue(pose);
}

static int RigidPoseEditorClass = core::ObjectFactory::RegisterObject()
    .add<RigidPoseEditor>("Edit a rigid pose by world translation and local XYZ degree increments");

} // namespace assist::utils
