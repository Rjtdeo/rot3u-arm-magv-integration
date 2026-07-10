#include <rclcpp/rclcpp.hpp>
#include <moveit/move_group_interface/move_group_interface.h>

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<rclcpp::Node>("commander_node");

  rclcpp::executors::SingleThreadedExecutor executor;
  executor.add_node(node);
  std::thread spinner([&executor]() { executor.spin(); });

  moveit::planning_interface::MoveGroupInterface arm(node, "arm");
  arm.setMaxVelocityScalingFactor(1.0);
  arm.setMaxAccelerationScalingFactor(1.0);

  RCLCPP_INFO(node->get_logger(), "Commander node ready. Planning group 'arm' loaded.");

  arm.setStartStateToCurrentState();
  arm.setNamedTarget("pose_1");

  moveit::planning_interface::MoveGroupInterface::Plan plan;
  bool success = (arm.plan(plan) == moveit::core::MoveItErrorCode::SUCCESS);

  if (success) {
    RCLCPP_INFO(node->get_logger(), "Plan succeeded, executing...");
    arm.execute(plan);
  } else {
    RCLCPP_ERROR(node->get_logger(), "Plan failed.");
  }

  rclcpp::shutdown();
  spinner.join();
  return 0;
}
