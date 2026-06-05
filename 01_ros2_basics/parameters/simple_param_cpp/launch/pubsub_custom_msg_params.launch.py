import launch
from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        # First node
        Node(
            package='simple_param_cpp',
            executable='pub_custom_msg_params',
            name='publisher_node',
            output='screen',
        ),
        # Second node
        Node(
            package='simple_param_cpp',
            executable='sub_custom_msg',
            name='subscriber_node',
            output='screen',
        ),
    ])
