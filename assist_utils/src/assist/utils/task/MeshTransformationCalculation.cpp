#include <assist/utils/task/MeshTransformationCalculation.h>
#include <assist/core/ObjectFactory.h>

namespace assist::utils {

int MeshTransformationCalculationClass = core::RegisterObject()
.add_task<MeshTransformationCalculation>(R"(* The `MeshTransformationCalculation` component computes the rigid
                 * transformation aligning two 3D meshes using an Iterative Closest Point
                 * (ICP) procedure. It takes two input meshes, estimates the optimal
                 * rotation, translation, and full 4×4 transformation matrix, and outputs
                 * these values for downstream processing. This node enables automatic
                 * geometric alignment within the task graph.)");

}

