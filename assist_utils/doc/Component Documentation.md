<p>This page is generated automatically.</p><p>Here you can find all the components listed in the factory for the plugin <strong>assist_utils</strong>.</p>

 + \ref ComponentassistutilsBlockEngine

 + \ref ComponentassistutilsInternalTester

 + \ref ComponentassistutilsConnectionTester

 + \ref ComponentassistutilsNotEngine

 + \ref ComponentassistutilsPrintSignal

 + \ref ComponentassistutilsInOutEngine

 + \ref ComponentassistutilsPosQuatFromRigid

 + \ref ComponentassistutilsQuatFromEuler

 + \ref ComponentassistutilsQuatProduct

 + \ref ComponentassistutilsRigidDiff

 + \ref ComponentassistutilsRigidProduct

 + \ref ComponentassistutilsRigidTransformCalculate

 + \ref ComponentassistutilsTextFileToString

 + \ref ComponentassistutilsTextToFile

 + \ref ComponentassistutilsTransformationMatrixMultiplication

 + \ref ComponentassistutilsVectorItemSelectionassistcoreVec3double

 + \ref ComponentassistutilsVectorItemSelectionstdvectorassistcoreVec3doublestdallocatorassistcoreVec3double

 + \ref ComponentassistutilsVectorItemSelectionassistcoreRigid3double


\defgroup Component Component


\defgroup Componentassist assist
\ingroup Component


\defgroup Componentassistutils assist::utils
\ingroup Componentassist


\defgroup ComponentassistutilsBlockEngine BlockEngine
\ingroup Componentassistutils
<h2>Description:</h2>
<p>BlockEngine: Block example (containing several nodes</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
</ul>
</details>


\defgroup ComponentassistutilsConnectionTester ConnectionTester
\ingroup Componentassistutils
<h2>Description:</h2>
<p>ConnectionTester: Meant to test all connections</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>link_in</strong>: For testing purposes</li></ul><h3>Output Links:</h3><ul><li><strong>link_out</strong>: For testing purposes</li></ul><h3>InOutput Links:</h3><ul><li><strong>link_inout</strong>: For testing purposes</li></ul><h3>Output Signals:</h3><ul><li><strong>signl_out</strong>: For testing purposes</li></ul><h2>Data List Input:</h2><ul><li><strong>list_in</strong>: For testing purposes</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: ConnectionTester: Meant to test all connections<ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnAnySignal</em>: {<strong>Input signal executing on OnAnySignal</strong>}</li><li><em>TaskInput_OnSignal</em>: {<strong>Input signal executing on bool</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>link_in</b> : For testing purposes</li>
<li><b>link_out</b> : For testing purposes</li>
<li><b>link_inout</b> : For testing purposes</li>
<li><b>data_out</b> : For testing purposes</li>
<li><b>list_in</b> : For testing purposes</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistutilsInOutEngine InOutEngine
\ingroup Componentassistutils
<h2>Description:</h2>
<p>InOutEngine: Propagates a boolean InOut value.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>InOutput Links:</h3><ul><li><strong>inout</strong>: InOut boolean value</li></ul><h3>Output Signals:</h3><ul><li><strong>sig</strong>:  sig</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: InOutEngine: Propagates a boolean InOut value.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>inout</b> : InOut boolean value</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistutilsInternalTester InternalTester
\ingroup Componentassistutils
<h2>Description:</h2>
<p>InternalTester : Tests that internal signal works</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Output Signals:</h3><ul><li><strong>output</strong>: Trigger if inner task has ran</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong>inputTask</strong>: Task which run the internal task<ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnAnySignal</em>: {<strong>Input signal executing on OnAnySignal</strong>}</li></ul></li></ul></li><li> <strong>internalTask</strong>: Task running internaly<ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnInternalSignal</em>: {<strong> 0x558bccac6088 INPUT=1 REQUIREMENT=0
</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistutilsNotEngine NotEngine
\ingroup Componentassistutils
<h2>Description:</h2>
<p>NotEngine: Inverts a boolean input and outputs the result.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>input</strong>: Boolean input value</li></ul><h3>Output Links:</h3><ul><li><strong>output</strong>: Inverted boolean output</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: NotEngine: Inverts a boolean input and outputs the result.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[input output ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li><li> <strong>storeLambda</strong>: Stores lambda<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[input ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>input</b> : Boolean input value</li>
<li><b>output</b> : Inverted boolean output</li>
<li><b>test</b> : test bool</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistutilsPosQuatFromRigid PosQuatFromRigid
\ingroup Componentassistutils
<h2>Description:</h2>
<p>PosQuatFromRigid task node: extracts the position and quaternion from a Rigid3d input.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>rigid</strong>: Input rigid body to extract position and orientation</li></ul><h3>Output Links:</h3><ul><li><strong>position</strong>: Output position extracted from rigid body</li><li><strong>quat</strong>: Output orientation as quaternion from rigid body</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: PosQuatFromRigid task node: extracts the position and quaternion from a Rigid3d input.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[rigid position quat ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>rigid</b> : Input rigid body to extract position and orientation</li>
<li><b>position</b> : Output position extracted from rigid body</li>
<li><b>quat</b> : Output orientation as quaternion from rigid body</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistutilsPrintSignal PrintSignal
\ingroup Componentassistutils
<h2>Description:</h2>
<p>PrintSignal: prints a message when any signal is received.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: PrintSignal: prints a message when any signal is received.<ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnAnySignal</em>: {<strong>Input signal executing on OnAnySignal</strong>}</li><li><em>TaskInput_OnSignal</em>: {<strong>Input signal executing on TaskEvent_Modification</strong>}</li><li><em>TaskInput_OnSignal</em>: {<strong>Input signal executing on RTEvent</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistutilsQuatFromEuler QuatFromEuler
\ingroup Componentassistutils
<h2>Description:</h2>
<p>QuatFromEuler task node: converts a Vec3d of Euler angles (degrees) into a quaternion output.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>euler</strong>: Input Euler angles in degrees</li></ul><h3>Output Links:</h3><ul><li><strong>quat</strong>: Output quaternion converted from Euler angles</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: QuatFromEuler task node: converts a Vec3d of Euler angles (degrees) into a quaternion output.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[euler quat ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>euler</b> : Input Euler angles in degrees</li>
<li><b>quat</b> : Output quaternion converted from Euler angles</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistutilsQuatProduct QuatProduct
\ingroup Componentassistutils
<h2>Description:</h2>
<p>QuatProduct task node: multiplies two quaternions to produce an output quaternion.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>in_A</strong>: First input quaternion</li><li><strong>in_B</strong>: Second input quaternion</li></ul><h3>Output Links:</h3><ul><li><strong>quat_out</strong>: Output quaternion product</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: QuatProduct task node: multiplies two quaternions to produce an output quaternion.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in_A in_B quat_out ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in_A</b> : First input quaternion</li>
<li><b>in_B</b> : Second input quaternion</li>
<li><b>quat_out</b> : Output quaternion product</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistutilsRigidDiff RigidDiff
\ingroup Componentassistutils
<h2>Description:</h2>
<p>
Computes the positional and angular difference between two rigid body transformations.

**Inputs**
- `in_A`, `in_B`: The two rigid transformations to compare.

**Outputs**
- `pos_diff`: Euclidean distance between the centers.
- `angle_diff`: Angular difference (in radians) between the orientations.
</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>in_A</strong>: Input rigid transform A</li><li><strong>in_B</strong>: Input rigid transform B</li></ul><h3>Output Links:</h3><ul><li><strong>pos_diff</strong>: Position difference magnitude</li><li><strong>angle_diff</strong>: Angular difference in radians</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: 
Computes the positional and angular difference between two rigid body transformations.

**Inputs**
- `in_A`, `in_B`: The two rigid transformations to compare.

**Outputs**
- `pos_diff`: Euclidean distance between the centers.
- `angle_diff`: Angular difference (in radians) between the orientations.
<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in_A in_B pos_diff angle_diff ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in_A</b> : Input rigid transform A</li>
<li><b>in_B</b> : Input rigid transform B</li>
<li><b>pos_diff</b> : Position difference magnitude</li>
<li><b>angle_diff</b> : Angular difference in radians</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistutilsRigidProduct RigidProduct
\ingroup Componentassistutils
<h2>Description:</h2>
<p>RigidProduct task node: multiplies two Rigid3d inputs to produce an output, with optional inversion of each input.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>inverseA</strong> (<em>bool</em>): Invert the first rigid body before multiplication</li><li><strong>inverseB</strong> (<em>bool</em>): Invert the second rigid body before multiplication</li></ul><h3>Input Links:</h3><ul><li><strong>in_A</strong>: First input rigid body</li><li><strong>in_B</strong>: Second input rigid body</li></ul><h3>Output Links:</h3><ul><li><strong>rigid_out</strong>: Output rigid body after multiplication</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: RigidProduct task node: multiplies two Rigid3d inputs to produce an output, with optional inversion of each input.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in_A in_B rigid_out ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in_A</b> : First input rigid body</li>
<li><b>in_B</b> : Second input rigid body</li>
<li><b>rigid_out</b> : Output rigid body after multiplication</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>inverseA</b> : Invert the first rigid body before multiplication</li>
<li><b>inverseB</b> : Invert the second rigid body before multiplication</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistutilsRigidTransformCalculate RigidTransformCalculate
\ingroup Componentassistutils
<h2>Description:</h2>
<p>RigidTransformCalculate task node: calculates the relative position and orientation between two Rigid3d inputs.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>rigid1</strong>: First input rigid body</li><li><strong>rigid2</strong>: Second input rigid body</li></ul><h3>Output Links:</h3><ul><li><strong>rigidOut</strong>: Output rigid body representing the transform from rigid1 to rigid2</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: RigidTransformCalculate task node: calculates the relative position and orientation between two Rigid3d inputs.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[rigid1 rigid2 rigidOut ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>rigid1</b> : First input rigid body</li>
<li><b>rigid2</b> : Second input rigid body</li>
<li><b>rigidOut</b> : Output rigid body representing the transform from rigid1 to rigid2</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistutilsTextFileToString TextFileToString
\ingroup Componentassistutils
<h2>Description:</h2>
<p>TextFileToString task node: converts a TextFile input into a std::string output.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>texfile</strong>: Input text file to convert to string</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: TextFileToString task node: converts a TextFile input into a std::string output.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[texfile ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>texfile</b> : Input text file to convert to string</li>
<li><b>script</b> : Output string containing file text</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistutilsTextToFile TextToFile
\ingroup Componentassistutils
<h2>Description:</h2>
<p>TextToFile task node: converts a double input into a TextFile output when triggered by any signal.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>script</strong>: Input numeric value to convert to text</li></ul><h3>Output Links:</h3><ul><li><strong>textfile</strong>: Output TextFile to store string data</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: TextToFile task node: converts a double input into a TextFile output when triggered by any signal.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[script textfile ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnAnySignal</em>: {<strong>Input signal executing on OnAnySignal</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>script</b> : Input numeric value to convert to text</li>
<li><b>textfile</b> : Output TextFile to store string data</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistutilsTransformationMatrixMultiplication TransformationMatrixMultiplication
\ingroup Componentassistutils
<h2>Description:</h2>
<p>TransformationMatrixMultiplication: multiplies two 4x4 matrices and outputs the resulting matrix.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>transformationMatrix1</strong>: First input transformation matrix</li><li><strong>transformationMatrix2</strong>: Second input transformation matrix</li></ul><h3>Output Links:</h3><ul><li><strong>transformationMatrixOut</strong>: Resulting transformation matrix after multiplication</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: TransformationMatrixMultiplication: multiplies two 4x4 matrices and outputs the resulting matrix.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[transformationMatrix1 transformationMatrix2 transformationMatrixOut ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>transformationMatrix1</b> : First input transformation matrix</li>
<li><b>transformationMatrix2</b> : Second input transformation matrix</li>
<li><b>transformationMatrixOut</b> : Resulting transformation matrix after multiplication</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistutilsVectorItemSelection VectorItemSelection
\ingroup Componentassistutils


\defgroup ComponentassistutilsVectorItemSelectionassistcoreRigid3double VectorItemSelection<assist::core::Rigid<3, double> >
\ingroup ComponentassistutilsVectorItemSelection
<h2>Description:</h2>
<p>VectorItemSelection: selects a single element or a single-element vector from an input vector based on the specified index.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>elemId</strong> (<em>unsigned int</em>): Index of element to select</li></ul><h3>Input Links:</h3><ul><li><strong>inVec</strong>: Input vector of elements</li></ul><h3>Output Links:</h3><ul><li><strong>outElem</strong>: Selected element from vector</li><li><strong>outElemVec</strong>: Vector containing selected element</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: VectorItemSelection: selects a single element or a single-element vector from an input vector based on the specified index.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[inVec outElem outElemVec ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>inVec</b> : Input vector of elements</li>
<li><b>outElem</b> : Selected element from vector</li>
<li><b>outElemVec</b> : Vector containing selected element</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>elemId</b> : Index of element to select</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistutilsVectorItemSelectionassistcoreVec3double VectorItemSelection<assist::core::Vec<3, double> >
\ingroup ComponentassistutilsVectorItemSelection
<h2>Description:</h2>
<p>VectorItemSelection: selects a single element or a single-element vector from an input vector based on the specified index.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>elemId</strong> (<em>unsigned int</em>): Index of element to select</li></ul><h3>Input Links:</h3><ul><li><strong>inVec</strong>: Input vector of elements</li></ul><h3>Output Links:</h3><ul><li><strong>outElem</strong>: Selected element from vector</li><li><strong>outElemVec</strong>: Vector containing selected element</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: VectorItemSelection: selects a single element or a single-element vector from an input vector based on the specified index.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[inVec outElem outElemVec ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>inVec</b> : Input vector of elements</li>
<li><b>outElem</b> : Selected element from vector</li>
<li><b>outElemVec</b> : Vector containing selected element</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>elemId</b> : Index of element to select</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistutilsVectorItemSelectionstdvectorassistcoreVec3doublestdallocatorassistcoreVec3double VectorItemSelection<std::vector<assist::core::Vec<3, double>, std::allocator<assist::core::Vec<3, double> > > >
\ingroup ComponentassistutilsVectorItemSelection
<h2>Description:</h2>
<p>VectorItemSelection: selects a single element or a single-element vector from an input vector based on the specified index.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>elemId</strong> (<em>unsigned int</em>): Index of element to select</li></ul><h3>Input Links:</h3><ul><li><strong>inVec</strong>: Input vector of elements</li></ul><h3>Output Links:</h3><ul><li><strong>outElem</strong>: Selected element from vector</li><li><strong>outElemVec</strong>: Vector containing selected element</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: VectorItemSelection: selects a single element or a single-element vector from an input vector based on the specified index.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[inVec outElem outElemVec ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>inVec</b> : Input vector of elements</li>
<li><b>outElem</b> : Selected element from vector</li>
<li><b>outElemVec</b> : Vector containing selected element</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>elemId</b> : Index of element to select</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


