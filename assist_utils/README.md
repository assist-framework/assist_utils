# assist_utils

## Overview

The `assist_utils` module provides utility components and task nodes for common data transformation operations in the Assist framework. It includes mathematical transformations, data conversion utilities, and UI widgets.

## Sub-modules

### assist_utils
Core utility task nodes for data transformation:

#### Rigid Body Transformations
- `RigidProduct` - Multiplies two Rigid3d transformations with optional inversion
- `RigidDiff` - Computes positional and angular differences between two rigid body transformations
- `RigidTransformCalculate` - Calculates relative position and orientation between two Rigid3d inputs
- `PosQuatFromRigid` - Extracts position and quaternion from a Rigid3d input

#### Quaternion Operations
- `QuatProduct` - Multiplies two quaternions
- `QuatFromEuler` - Converts Euler angles (degrees) to quaternion

#### Matrix Operations
- `TransformationMatrixMultiplication` - Multiplies two 4x4 transformation matrices

#### Data Conversion
- `TextToFile` - Converts a double input to a TextFile output when triggered
- `TextFileToString` - Converts a TextFile to a std::string
- `VectorItemSelection` - Selects a single element from a vector by index

#### Utility Tasks
- `NotEngine` - Boolean inverter for signal processing
- `PrintSignal` - Debug utility that prints messages on signal reception
- `InOutEngine` - Propagates boolean InOut values
- `BlockEngine` - Example block containing multiple nodes

#### Data Types
- `Button` - Simple named utility object with label management

### assist_utils_widget
UI widget components for visual interaction:
- Utility widgets for the Assist visual framework

### assist_utils_gl
OpenGL visualization utilities:
- `PointCloudDebug` - Point cloud visualization helper (currently disabled)

### assist_utils_node-editor
Node editor extensions for visual workflow editing.

## Dependencies

- `assist_core` - Core Assist framework

## Usage

Register the plugin in your Assist application to access utility transformation nodes. These nodes can be connected in workflows to perform common data transformations without custom code.
