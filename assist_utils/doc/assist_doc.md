\defgroup -Data Data
\defgroup -Data-assist assist
\ingroup -Data
\defgroup -Data-assist-utils utils
\ingroup -Data-assist
\defgroup -Data-assist-utils-Button Button
\ingroup -Data-assist-utils
##Description
Button
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component

\defgroup -Data-assist-utils-PointSelector PointSelector
\ingroup -Data-assist-utils
##Description
PointSelector
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component

\defgroup -Task Task
\defgroup -Task-assist assist
\ingroup -Task
\defgroup -Task-assist-utils utils
\ingroup -Task-assist
\defgroup -Task-assist-utils-Add2DGaussianNoise Add2DGaussianNoise
\ingroup -Task-assist-utils
##Description
Add2DGaussianNoise
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
+ **updateNoise** (<em>bool</em>): <br>Rotation Quaternion
+ **bias** (<em>assist::core::Vec<2, float></em>): <br>Distance 
+ **std** (<em>assist::core::Vec<2, float></em>): <br>Range
##Input Links: 
+ __input__ : Scheduler
##Output Links: 
+ __output__ : Rotation center
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-AddToVector AddToVector
\ingroup -Task-assist-utils
##Description
AddToVector
\defgroup -Task-assist-utils-AddToVector-assist-core-Rigid-3-double- AddToVector<assist::core::Rigid<3, double> >
\ingroup -Task-assist-utils-AddToVector 
##Description
AddToVector
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __inElem__ : dataType
##Output Links: 
+ __outVec__ : dataType
##Input Signals: 
+ __signal_add__ : signal to add input element in vector
+ __signal_clear__ : signal to clear output vector
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-AddToVector-assist-core-Rigid-3-double- AddToVector<assist::core::Rigid<3, double> >
\ingroup -Task-assist-utils-AddToVector 
##Description
AddToVector
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __inElem__ : dataType
##Output Links: 
+ __outVec__ : dataType
##Input Signals: 
+ __signal_add__ : signal to add input element in vector
+ __signal_clear__ : signal to clear output vector
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-AddToVector-assist-core-Rigid-3-double- AddToVector<assist::core::Rigid<3, double> >
\ingroup -Task-assist-utils-AddToVector 
##Description
AddToVector
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __inElem__ : dataType
##Output Links: 
+ __outVec__ : dataType
##Input Signals: 
+ __signal_add__ : signal to add input element in vector
+ __signal_clear__ : signal to clear output vector
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-CentroidCalculation CentroidCalculation
\ingroup -Task-assist-utils
##Description
CentroidCalculation
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __mesh__ : Mesh 1
##Output Links: 
+ __centroid__ : Centroid
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-DataExporter DataExporter
\ingroup -Task-assist-utils
##Description
DataExporter
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __filePath__ : File Path
+ __filePathAngle__ : File Path
+ __filePathStress__ : File Path
+ __tipPos__ : Block Data To Save
+ __ciblePos__ : Block Data To Save
+ __saveValue__ : Block Data To Save
+ __endReached__ : endReached
+ __tangeant__ : tangeant
+ __needle__ : needle
+ __dQ__ : dq
+ __stress__ : stress
##Output Links: 
+ __outError__ :  error out
##Input Signals: 
+ __scheduler__ : scheduler
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-InOutEngine InOutEngine
\ingroup -Task-assist-utils
##Description
NotEngine
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##InOutput Links: 
+ __bool__ : link to scheduling data
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-MarkerBarycentricCompute MarkerBarycentricCompute
\ingroup -Task-assist-utils
##Description
MarkerBarycentricCompute
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __markers__ : Markers
+ __markerInhale__ : d_markerInhale
+ __markerExhale__ : d_markerExhale
##Output Links: 
+ __baryCoord__ : baryCoord
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-MarkerCompute MarkerCompute
\ingroup -Task-assist-utils
##Description
MarkerCompute
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __markerInhale__ : d_markerInhale
+ __markerExhale__ : d_markerExhale
+ __baryCoordIn__ : baryCoord
##Output Links: 
+ __markerDirect__ : markerDirect
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-MeshDifferences MeshDifferences
\ingroup -Task-assist-utils
##Description
MeshDifferences
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __mesh1__ : Mesh 1
+ __mesh2__ : mesh 2
+ __cible__ : mesh 2
##Output Links: 
+ __diff__ : Differences
+ __avgdiff__ : Differences
+ __errorTipCible__ : Differences
+ __size__ : size
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-MeshScaler MeshScaler
\ingroup -Task-assist-utils
##Description
MeshScaler
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __mesh__ : Mesh 1
+ __meshTarget__ : Mesh 1
+ __distance1__ : scale
+ __distance2__ : scale
+ __scale__ : scale
##Output Links: 
+ __meshScaled__ : mesh Scaled
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-MeshScalerAroundCenter MeshScalerAroundCenter
\ingroup -Task-assist-utils
##Description
MeshScalerAroundCenter
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __mesh__ : Mesh 1
+ __meshToScale__ : Mesh TO Scale
+ __scale__ : scale
##Output Links: 
+ __meshScaled__ : mesh Scaled
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-MeshTransformWithRigid MeshTransformWithRigid
\ingroup -Task-assist-utils
##Description
MeshTransformWithRigid
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __meshIn__ : Mesh In
+ __rigid__ : Rigid
##Output Links: 
+ __meshOut__ : Mesh Out
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-MeshTransformation MeshTransformation
\ingroup -Task-assist-utils
##Description
MeshTransformation
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __mesh1__ : Mesh 1
+ __transformationMatrix__ : transformationMatrix
##Output Links: 
+ __mesh2__ : mesh 2
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-MeshTransformationCalculation MeshTransformationCalculation
\ingroup -Task-assist-utils
##Description
MeshTransformationCalculation
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __mesh1__ : Mesh 1
+ __mesh2__ : Mesh 2
##Output Links: 
+ __translation__ : Translation
+ __rotation__ : Rotation
+ __transformationMatrix__ : Transformation Matrix
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-NotEngine NotEngine
\ingroup -Task-assist-utils
##Description
NotEngine
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
+ **trigger** (<em>bool</em>): <br>Number of ms ellapsed between updates
##Input Links: 
+ __input__ : link to scheduling data
+ __input2__ : link to scheduling data
##Output Links: 
+ __output__ : Number of ms ellapsed between updates
+ __output2__ : Number of ms ellapsed between updates
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-PosQuatFromRigid PosQuatFromRigid
\ingroup -Task-assist-utils
##Description
PosQuatFromRigid
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __rigid__ : Output quat
##Output Links: 
+ __position__ : Input positions
+ __quat__ : Input quat
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-PrintSignal PrintSignal
\ingroup -Task-assist-utils
##Description
NotEngine
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Signals: 
+ __signal__ : link to scheduling data
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-QuatFromEuler QuatFromEuler
\ingroup -Task-assist-utils
##Description
QuatFromEuler
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __euler__ : Euler angles
##Output Links: 
+ __quat__ : Output quat
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-QuatProduct QuatProduct
\ingroup -Task-assist-utils
##Description
QuatProduct
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __in_A__ : Input quat
+ __in_B__ : Euler angles
##Output Links: 
+ __quat_out__ : Output quat
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-RespiratorySimulator RespiratorySimulator
\ingroup -Task-assist-utils
##Description
RespiratorySimulator
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __markers__ : Mesh 1
+ __displacement__ : mesh 2
+ __d_dx__ : small displacement
##Output Links: 
+ __markersOut__ : Mesh 1
##Input Signals: 
+ __scheduler__ : Scheduler
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-RigidDiff RigidDiff
\ingroup -Task-assist-utils
##Description
RigidDiff
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __in_A__ : Input rigid A
+ __in_B__ : Input rigid B
##Output Links: 
+ __pos_diff__ : Position difference
+ __angle_diff__ : Angle difference in rad
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-RigidFromPosQuat RigidFromPosQuat
\ingroup -Task-assist-utils
##Description
RigidFromPosQuat
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __position__ : Input positions
+ __quat__ : Input quat
##Output Links: 
+ __rigid__ : Output quat
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-RigidProduct RigidProduct
\ingroup -Task-assist-utils
##Description
RigidProduct
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
+ **inverseA** (<em>bool</em>): <br>Inverse in_A before multiplication
+ **inverseB** (<em>bool</em>): <br>Inverse in_B before multiplication
##Input Links: 
+ __in_A__ : Input quat
+ __in_B__ : Euler angles
##Output Links: 
+ __rigid_out__ : Output quat
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-RigidTransformCalculate RigidTransformCalculate
\ingroup -Task-assist-utils
##Description
RigidTransformCalculate
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __rigid1__ : rigid1
+ __rigid2__ : rigid2
##Output Links: 
+ __rigidOut__ : Rigid Out
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-TextFileToString TextFileToString
\ingroup -Task-assist-utils
##Description
Simple component embedding a DataTerminal. All commands are redirected to python interpretor
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
+ **script** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Script data
##Input Links: 
+ __texfile__ : Signal To trigger
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-TextToFile TextToFile
\ingroup -Task-assist-utils
##Description
Simple component embedding a DataTerminal. All commands are redirected to python interpretor
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __script__ : Script data
##Output Links: 
+ __texfile__ : Signal To trigger
##Input Signals: 
+ __signal__ : Simulation data
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-TransformationMatrixMultiplication TransformationMatrixMultiplication
\ingroup -Task-assist-utils
##Description
TransformationMatrixMultiplication
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __transformationMatrix1__ : transformationMatrix 1
+ __transformationMatrix2__ : transformationMatrix 2
##Output Links: 
+ __transformationMatrixOut__ : Transformation Matrix Out
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-VectorItemSelection VectorItemSelection
\ingroup -Task-assist-utils
##Description
VectorItemSelection
\defgroup -Task-assist-utils-VectorItemSelection-assist-core-Rigid-3-double- VectorItemSelection<assist::core::Rigid<3, double> >
\ingroup -Task-assist-utils-VectorItemSelection 
##Description
VectorItemSelection
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
+ **elemId** (<em>unsigned int</em>): <br>elemId
##Input Links: 
+ __inVec__ : dataType
##Output Links: 
+ __outElem__ : dataType
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-VectorItemSelection-assist-core-Rigid-3-double- VectorItemSelection<assist::core::Rigid<3, double> >
\ingroup -Task-assist-utils-VectorItemSelection 
##Description
VectorItemSelection
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
+ **elemId** (<em>unsigned int</em>): <br>elemId
##Input Links: 
+ __inVec__ : dataType
##Output Links: 
+ __outElem__ : dataType
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-VectorItemSelection-assist-core-Rigid-3-double- VectorItemSelection<assist::core::Rigid<3, double> >
\ingroup -Task-assist-utils-VectorItemSelection 
##Description
VectorItemSelection
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
+ **elemId** (<em>unsigned int</em>): <br>elemId
##Input Links: 
+ __inVec__ : dataType
##Output Links: 
+ __outElem__ : dataType
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-utils-VectorToOrthonormalBasis VectorToOrthonormalBasis
\ingroup -Task-assist-utils
##Description
VectorToOrthonormalBasis
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __d_inPoints__ : d_inPoints
##Output Links: 
+ __d_outRigid__ : d_outRigid
+ __debugPoints__ : debugPoints for openGL rendering
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

