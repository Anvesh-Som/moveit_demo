#include <chrono>
#include <memory>
#include <string>
#include <thread>

#include <rclcpp/rclcpp.hpp>
#include <moveit/move_group_interface/move_group_interface.hpp>

using moveit::planning_interface::MoveGroupInterface;
using namespace std::chrono_literals;

static bool planAndExecuteNamedTarget(
  MoveGroupInterface& move_group,
  const std::string& target_name,
  const rclcpp::Logger& logger)
{
  move_group.setStartStateToCurrentState();

  const bool target_ok = move_group.setNamedTarget(target_name);
  if (!target_ok)
  {
    RCLCPP_ERROR(logger, "Named target '%s' was not found.", target_name.c_str());
    return false;
  }

  MoveGroupInterface::Plan plan;
  const bool plan_success = static_cast<bool>(move_group.plan(plan));
  if (!plan_success)
  {
    RCLCPP_ERROR(logger, "Planning to named target '%s' failed.", target_name.c_str());
    return false;
  }

  const auto exec_result = move_group.execute(plan);
  if (exec_result != moveit::core::MoveItErrorCode::SUCCESS)
  {
    RCLCPP_ERROR(logger, "Execution to named target '%s' failed.", target_name.c_str());
    return false;
  }

  move_group.stop();
  return true;
}

int main(int argc, char* argv[])
{
  rclcpp::init(argc, argv);

  auto node = std::make_shared<rclcpp::Node>(
    "pick_place",
    rclcpp::NodeOptions().automatically_declare_parameters_from_overrides(true));

  auto logger = node->get_logger();

  // Parameters
  std::string arm_group;
  std::string hand_group;
  std::string Pose1;
  std::string Pose2;
  std::string open_pose;
  std::string close_pose;
  double arm_planning_time;
  double hand_planning_time;
  double arm_velocity_scaling;
  double arm_acceleration_scaling;

  node->get_parameter_or("arm_group", arm_group, std::string("panda_arm"));
  node->get_parameter_or("hand_group", hand_group, std::string("hand"));
  node->get_parameter_or("Pose1", Pose1, std::string("Pose1"));
  node->get_parameter_or("Pose2", Pose2, std::string("Pose2"));
  node->get_parameter_or("open_pose", open_pose, std::string("open"));
  node->get_parameter_or("close_pose", close_pose, std::string("close"));
  node->get_parameter_or("arm_planning_time", arm_planning_time, 10.0);
  node->get_parameter_or("hand_planning_time", hand_planning_time, 5.0);
  node->get_parameter_or("arm_velocity_scaling", arm_velocity_scaling, 0.2);
  node->get_parameter_or("arm_acceleration_scaling", arm_acceleration_scaling, 0.2);

  // const std::string arm_group = node->declare_parameter<std::string>("arm_group", "panda_arm");
  // const std::string hand_group = node->declare_parameter<std::string>("hand_group", "hand");

  // const std::string pose1 = node->declare_parameter<std::string>("pose1", "pose1");
  // const std::string pose2 = node->declare_parameter<std::string>("pose2", "pose2");
  // const std::string open_pose = node->declare_parameter<std::string>("open_pose", "open");
  // const std::string close_pose = node->declare_parameter<std::string>("close_pose", "close");

  // const double arm_planning_time = node->declare_parameter<double>("arm_planning_time", 10.0);
  // const double hand_planning_time = node->declare_parameter<double>("hand_planning_time", 5.0);
  // const double arm_velocity_scaling = node->declare_parameter<double>("arm_velocity_scaling", 0.2);
  // const double arm_acceleration_scaling = node->declare_parameter<double>("arm_acceleration_scaling", 0.2);

  // Executor thread: recommended pattern for MoveIt interaction with ROS
  rclcpp::executors::SingleThreadedExecutor executor;
  executor.add_node(node);
  std::thread spinner([&executor]() { executor.spin(); });

  // Move groups
  MoveGroupInterface arm(node, arm_group);
  MoveGroupInterface hand(node, hand_group);

  arm.setPlanningTime(arm_planning_time);
  arm.setMaxVelocityScalingFactor(arm_velocity_scaling);
  arm.setMaxAccelerationScalingFactor(arm_acceleration_scaling);

  hand.setPlanningTime(hand_planning_time);

  RCLCPP_INFO(logger, "Arm group: %s", arm_group.c_str());
  RCLCPP_INFO(logger, "Hand group: %s", hand_group.c_str());
  RCLCPP_INFO(logger, "Planning frame: %s", arm.getPlanningFrame().c_str());
  RCLCPP_INFO(logger, "End effector link: %s", arm.getEndEffectorLink().c_str());

  // Small pause so everything is fully connected
  std::this_thread::sleep_for(1s);

  RCLCPP_INFO(logger, "Moving arm to pose1: %s", Pose1.c_str());
  if (!planAndExecuteNamedTarget(arm, Pose1, logger))
  {
    rclcpp::shutdown();
    spinner.join();
    return 1;
  }

  std::this_thread::sleep_for(500ms);

  RCLCPP_INFO(logger, "Closing gripper with named target: %s", close_pose.c_str());
  if (!planAndExecuteNamedTarget(hand, close_pose, logger))
  {
    rclcpp::shutdown();
    spinner.join();
    return 1;
  }

  std::this_thread::sleep_for(500ms);

  RCLCPP_INFO(logger, "Moving arm to pose2: %s", Pose2.c_str());
  if (!planAndExecuteNamedTarget(arm, Pose2, logger))
  {
    rclcpp::shutdown();
    spinner.join();
    return 1;
  }

  std::this_thread::sleep_for(500ms);

  RCLCPP_INFO(logger, "Opening gripper with named target: %s", open_pose.c_str());
  if (!planAndExecuteNamedTarget(hand, open_pose, logger))
  {
    rclcpp::shutdown();
    spinner.join();
    return 1;
  }

    std::this_thread::sleep_for(500ms);

  RCLCPP_INFO(logger, "Moving arm back to pose1: %s", Pose1.c_str());
  if (!planAndExecuteNamedTarget(arm, Pose1, logger))
  {
    rclcpp::shutdown();
    spinner.join();
    return 1;
  }

  RCLCPP_INFO(logger, "Pick-and-place sequence completed.");

  rclcpp::shutdown();
  spinner.join();
  return 0;
}
