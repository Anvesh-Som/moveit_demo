# ENPM661 Project 4 - Panda Pick and Place using MoveIt 2

## Overview

This project demonstrates a simple pick-and-place style motion sequence for the **Franka Panda** robot using **MoveIt 2** on **ROS 2 Jazzy** in **RViz**.

The package executes the following sequence:

1. Move the arm to `Pose1`
2. Close the gripper
3. Move the arm to `Pose2`
4. Open the gripper
5. Move arm back to `Pose1`

---

## Special Libraries Used

This package uses the following ROS 2 / MoveIt libraries:

- `rclcpp`
- `moveit_ros_planning_interface`
- `moveit_configs_utils`
- `launch`
- `launch_ros`

System packages used:

- `ros-jazzy-moveit`
- `ros-jazzy-rmw-cyclonedds-cpp`
- `ros-jazzy-ros2-control`
- `ros-jazzy-ros2-controllers`

---

## Workspace Setup

This package is intended to be used inside a ROS 2 workspace together with a generated Panda MoveIt configuration package.

Expected workspace structure:

```bash
project4_ws/
└── src/
    └── package_anvesh/
```

Where:
- `package_anvesh` is this C++ package

---

## Required MoveIt Setup

Before running this package, the Panda MoveIt configuration must already be working correctly in RViz.

The following planning groups should exist in `panda_moveit_config`:

- `panda_arm`
- `hand`

The following named poses should exist:

### For group `panda_arm`
- `Pose1`
- `Pose2`

### For group `hand`
- `open`
- `close`

---

## How to Setup the Package

### 1. Source ROS 2 Jazzy

```bash
source /opt/ros/jazzy/setup.bash
```

### 2. Go to the workspace

```bash
cd ~/Documents/planning/project4_ws
```

### 3. Build the workspace

```bash
colcon build
```

### 4. Source the workspace

```bash
source install/setup.bash
```

### 5. Set middleware

CycloneDDS is recommended for stable communication:

```bash
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
```

---

## How to Run the Package

Open **two terminals**.

### Terminal 1: Launch Panda MoveIt demo

```bash
source /opt/ros/jazzy/setup.bash
source ~/Documents/planning/project4_ws/install/setup.bash
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp

ros2 launch panda_moveit_config demo.launch.py
```

This launches:

- Panda robot model
- MoveIt `move_group`
- RViz
- fake ros2_control controllers

### Terminal 2: Run this package

```bash
source /opt/ros/jazzy/setup.bash
source ~/Documents/planning/project4_ws/install/setup.bash
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp

ros2 launch package_anvesh pick_place.launch.py
```

This executes the sequence:

1. Move arm to `Pose1`
2. Close gripper
3. Move arm to `Pose2`
4. Open gripper

---

## Rebuild After Changes

If changes are made to the C++ source, launch file, or MoveIt configuration, rebuild the workspace:

```bash
cd ~/Documents/planning/project4_ws
colcon build
source install/setup.bash
```

---

## Notes

- This package is designed only for **RViz-based motion planning**.
- It does not use Gazebo.
- It does not physically grasp an object; it only demonstrates the arm and gripper motion sequence.
- If planning fails, ensure:
  - `panda_moveit_config` is correctly generated
  - controllers are loaded properly
  - `joint_limits.yaml` contains acceleration limits
  - the named poses exist exactly as used in the code

---

## Author

Anvesh