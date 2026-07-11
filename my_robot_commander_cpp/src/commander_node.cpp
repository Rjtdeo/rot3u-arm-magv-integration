#include <rclcpp/rclcpp.hpp>
#include <moveit/move_group_interface/move_group_interface.h>
#include <example_interfaces/msg/bool.hpp>
#include <example_interfaces/msg/float64_multi_array.hpp>

using moveit::planning_interface::MoveGroupInterface;
using example_interfaces::msg::Bool;
using example_interfaces::msg::Float64MultiArray;

class Commander
{
public:
  explicit Commander(const std::shared_ptr<rclcpp::Node> & node)
  : node_(node)
  {
    arm_ = std::make_shared<MoveGroupInterface>(node_, "arm");
    gripper_ = std::make_shared<MoveGroupInterface>(node_, "gripper");

    arm_->setMaxVelocityScalingFactor(1.0);
    arm_->setMaxAccelerationScalingFactor(1.0);
    gripper_->setMaxVelocityScalingFactor(1.0);
    gripper_->setMaxAccelerationScalingFactor(1.0);

    gripper_sub_ = node_->create_subscription<Bool>(
      "open_gripper", 10,
      std::bind(&Commander::openGripperCallback, this, std::placeholders::_1));

    joint_sub_ = node_->create_subscription<Float64MultiArray>(
      "joint_command", 10,
      std::bind(&Commander::jointCommandCallback, this, std::placeholders::_1));

    RCLCPP_INFO(node_->get_logger(), "Commander ready. Listening on /open_gripper and /joint_command.");
  }

  bool planAndExecute(MoveGroupInterface & group)
  {
    MoveGroupInterface::Plan plan;
    bool success = (group.plan(plan) == moveit::core::MoveItErrorCode::SUCCESS);
    if (success) {
      RCLCPP_INFO(node_->get_logger(), "Plan succeeded, executing...");
      group.execute(plan);
    } else {
      RCLCPP_ERROR(node_->get_logger(), "Plan failed.");
    }
    return success;
  }

  void goToNamedTarget(MoveGroupInterface & group, const std::string & name)
  {
    group.setStartStateToCurrentState();
    group.setNamedTarget(name);
    planAndExecute(group);
  }

  void goToJointTarget(const std::vector<double> & joint_values)
  {
    arm_->setStartStateToCurrentState();
    arm_->setJointValueTarget(joint_values);
    planAndExecute(*arm_);
  }

  void openGripper()
  {
    goToNamedTarget(*gripper_, "gripper_open");
  }

  void closeGripper()
  {
    goToNamedTarget(*gripper_, "gripper_closed");
  }

private:
  void openGripperCallback(const Bool::SharedPtr msg)
  {
    if (msg->data) {
      openGripper();
    } else {
      closeGripper();
    }
  }

  void jointCommandCallback(const Float64MultiArray::SharedPtr msg)
  {
    if (msg->data.size() != 6) {
      RCLCPP_ERROR(node_->get_logger(), "joint_command expects 6 values, got %zu", msg->data.size());
      return;
    }
    goToJointTarget(msg->data);
  }

  std::shared_ptr<rclcpp::Node> node_;
  std::shared_ptr<MoveGroupInterface> arm_;
  std::shared_ptr<MoveGroupInterface> gripper_;
  rclcpp::Subscription<Bool>::SharedPtr gripper_sub_;
  rclcpp::Subscription<Float64MultiArray>::SharedPtr joint_sub_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<rclcpp::Node>("commander_node");
  Commander commander(node);
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
