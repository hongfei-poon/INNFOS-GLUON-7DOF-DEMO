# MoveIt + Gazebo Robot Simulation Demo

A ROS-based robot motion planning and simulation demonstration project, integrating the MoveIt Motion Planning Framework with the Gazebo physics simulation environment.

## Overview

### 1. Multi-Robot Support
This project includes configurations for three robotic arms with different degrees of freedom:

- **Gluon Arm** (`gluon_planning`) - 5-DOF robotic arm with gripper end-effector
- **Five DOF Arm** (`five_dof`) - 5-degree-of-freedom robotic arm
- **Seven DOF Arm** (`seven_dof`) - 7-degree-of-freedom redundant robotic arm

### 2. Motion Planning
- Motion planning based on **MoveIt Motion Planning Framework**
- Support for joint-space and Cartesian-space planning
- Trajectory optimization and collision detection
- OMPL (Open Motion Planning Library) as the default planner

### 3. Gazebo Physics Simulation
- Complete Gazebo simulation environment configuration
- Physics engine for realistic dynamics simulation
- Sensor simulation support (cameras, LiDAR, etc.)
- Custom world environment loading

### 4. External Data Interface
- UDP socket interface for receiving external orientation data (Roll, Pitch, Yaw)
- Real-time mapping of external orientation to robotic arm end-effector poses
- Synchronized control between external input and robotic arm motion

### 5. Visualization & Debugging
- RViz visualization interface for motion planning verification
- Trajectory playback and slow-motion analysis
- Real-time display of joint states, TF transforms, and more

## Project Structure

```
.
├── gluon_planning/          # Gluon arm MoveIt configuration
│   ├── launch/              # Launch files
│   ├── src/plan.cpp         # Motion planning program
│   └── scripts/             # Python scripts
├── five_dof/                # 5-DOF arm MoveIt configuration
├── seven_dof/               # 7-DOF arm MoveIt configuration
└── mastering_ros_robot_description_pkg/  # Robot description package
```

## System Dependencies

- ROS Melodic / Noetic
- MoveIt
- Gazebo
- OMPL

## Use Cases

- Robot motion planning algorithm validation
- Robotic arm path planning simulation testing
- Multi-DOF robotic arm control strategy development
- Teleoperation and human-robot interaction demonstrations
