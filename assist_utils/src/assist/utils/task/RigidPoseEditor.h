#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskInputs.h>
#include <assist/core/type/RigidTypes.h>

namespace assist::utils {

// Device-independent rigid-pose editor. Translation and local XYZ Euler
// increments are consumed once; changing the pose directly is also supported.
class RigidPoseEditor final : public core::SimpleTaskNode,
                              public core::TaskInput_OnModification,
                              public core::TaskInput_OnTaskValidation {
public:
    core::Params<Rigid3d> p_position;
    core::Params<Vec3d> p_translate;
    core::Params<Vec3d> p_rotate;
    core::DataOut<Vec3d> d_origin;
    core::DataOut<Quatd> d_orientation;
    core::DataOut<Vec3d> d_angle;
    core::DataOut<Rigid3d> d_transform;

    RigidPoseEditor();
    ~RigidPoseEditor() override;
    void on_modification(core::TaskEvent_Modification*) override;
    void on_validation(core::TaskEvent_TaskValidation*) override;

private:
    void update();
    bool m_updating = false;
};

} // namespace assist::utils
