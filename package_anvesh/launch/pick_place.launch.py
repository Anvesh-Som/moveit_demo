
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node

from moveit_configs_utils import MoveItConfigsBuilder


def generate_launch_description():
    pose1_arg = DeclareLaunchArgument("homePose1", default_value="homePose1")
    pose2_arg = DeclareLaunchArgument("putPose2", default_value="putPose2")
    open_pose_arg = DeclareLaunchArgument("open_pose", default_value="open")
    close_pose_arg = DeclareLaunchArgument("close_pose", default_value="close")
    arm_group_arg = DeclareLaunchArgument("arm_group", default_value="arm")
    hand_group_arg = DeclareLaunchArgument("hand_group", default_value="hand")

    moveit_config = MoveItConfigsBuilder(
        "panda",
        package_name="moveit_config"
    ).to_moveit_configs()

    pick_place_node = Node(
        package="package_aloomba",
        executable="demo",
        output="screen",
        parameters=[
            moveit_config.to_dict(),
            {
                "homePose1": LaunchConfiguration("homePose1"),
                "putPose2": LaunchConfiguration("putPose2"),
                "open_pose": LaunchConfiguration("open_pose"),
                "close_pose": LaunchConfiguration("close_pose"),
                "arm_group": LaunchConfiguration("arm_group"),
                "hand_group": LaunchConfiguration("hand_group"),
                "arm_planning_time": 10.0,
                "hand_planning_time": 5.0,
                "arm_velocity_scaling": 0.2,
                "arm_acceleration_scaling": 0.2,
            },
        ],
    )

    return LaunchDescription([
        pose1_arg,
        pose2_arg,
        open_pose_arg,
        close_pose_arg,
        arm_group_arg,
        hand_group_arg,
        pick_place_node,
    ])