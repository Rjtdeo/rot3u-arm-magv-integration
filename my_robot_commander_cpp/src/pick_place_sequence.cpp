#include <rclcpp/rclcpp.hpp>
#include <example_interfaces/msg/bool.hpp>
#include <example_interfaces/msg/float64_multi_array.hpp>
#include <chrono>
#include <thread>

using example_interfaces::msg::Bool;
using example_interfaces::msg::Float64MultiArray;
using namespace std::chrono_literals;

class PickPlaceSequence : public rclcpp::Node
{
public:
  PickPlaceSequence()
  : Node("pick_place_sequence")
  {
    gripper_pub_ = create_publisher<Bool>("open_gripper", 10);
    joint_pub_ = create_publisher<Float64MultiArray>("joint_command", 10);
  }

  void openGripper()
  {
    Bool msg;
    msg.data = true;
    RCLCPP_INFO(get_logger(), "Opening gripper...");
    gripper_pub_->publish(msg);
    std::this_thread::sleep_for(3s);
  }

  void closeGripper()
  {
    Bool msg;
    msg.data = false;
    RCLCPP_INFO(get_logger(), "Closing gripper...");
    gripper_pub_->publish(msg);
    std::this_thread::sleep_for(3s);
  }

  void goToJoints(const std::vector<double> & joints, const std::string & label)
  {
    Float64MultiArray msg;
    msg.data = joints;
    RCLCPP_INFO(get_logger(), "Moving to: %s", label.c_str());
    joint_pub_->publish(msg);
    std::this_thread::sleep_for(4s);
  }

private:
  rclcpp::Publisher<Bool>::SharedPtr gripper_pub_;
  rclcpp::Publisher<Float64MultiArray>::SharedPtr joint_pub_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<PickPlaceSequence>();

  std::this_thread::sleep_for(2s);

  RCLCPP_INFO(node->get_logger(), "=== Starting pick-and-place sequence ===");

  node->openGripper();
  node->goToJoints({0.0, 0.0, 0.0, 0.0, 0.0, 0.0}, "home (straight, gripper open)");

  node->goToJoints({0.5, 1.2, 1.2, 0.0, 0.0, 0.0}, "down toward pickup corner (gripper still open)");
  node->closeGripper();

  node->goToJoints({0.5, 0.6, 0.6, 0.0, 0.0, 0.0}, "lift up (holding, gripper closed)");
  node->goToJoints({0.0, 0.6, 0.6, 0.0, 0.0, 0.0}, "transport (mid-lift, gripper closed)");
  node->goToJoints({-0.5, 0.6, 0.6, 0.0, 0.0, 0.0}, "over drop-off corner (gripper closed)");

  node->goToJoints({-0.5, 1.2, 1.2, 0.0, 0.0, 0.0}, "down to place (gripper still closed)");
  node->openGripper();

  node->goToJoints({-0.5, 0.6, 0.6, 0.0, 0.0, 0.0}, "lift up after release (gripper open)");
  node->goToJoints({0.0, 0.0, 0.0, 0.0, 0.0, 0.0}, "return home (gripper open)");

  RCLCPP_INFO(node->get_logger(), "=== Sequence complete ===");

  rclcpp::shutdown();
  return 0;
}
