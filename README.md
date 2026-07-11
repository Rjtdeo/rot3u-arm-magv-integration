# ROT3U Arm + MAGV Rover Integration

ROS2 Humble project integrating a ROT3U 6DOF robotic arm (MG996R servos, PCA9685 driver) 
with a MAGV rover, building toward a full autonomous pick-and-place pipeline.

## Project Goal

Six-phase state machine: SEARCH → APPROACH → ALIGN → PICK → TRANSPORT → PLACE → DONE

## Packages

- **my_robot_description** — URDF/Xacro model of the 6-axis arm + parallel gripper
- **my_robot_moveit_config** — MoveIt 2 configuration (planning groups, controllers, kinematics)
- **my_robot_bringup** — Custom launch file starting the full stack (description, ros2_control, MoveIt, RViz)
- **my_robot_commander_cpp** — C++ commander node exposing `/open_gripper` and `/joint_command` topics for programmatic arm control, plus a scripted pick-and-place sequence demo

## Status

- ✅ Full 6DOF arm URDF, hand-built and verified joint-by-joint
- ✅ Parallel gripper with mimic joint
- ✅ Complete MoveIt 2 configuration, tested against mock hardware
- ✅ Custom bringup package (single-command startup)
- ✅ Working C++ commander node with topic-based control
- ✅ Scripted pick-and-place sequence demo
- ⏳ Real hardware integration (ros2_control hardware interface for PCA9685) — pending
- ⏳ Sensor-fusion-driven autonomous SEARCH/APPROACH — pending

## Environment

- Ubuntu 22.04 LTS
- ROS2 Humble
- MoveIt 2

## Usage

```bash
# Build
colcon build
source install/setup.bash

# Launch full stack
ros2 launch my_robot_bringup my_robot.launch.xml

# Run commander node (separate terminal)
ros2 run my_robot_commander_cpp commander_node

# Test gripper
ros2 topic pub --once /open_gripper example_interfaces/msg/Bool "{data: true}"

# Run pick-and-place demo
ros2 run my_robot_commander_cpp pick_place_sequence
```
