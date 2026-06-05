import launch
from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        # First node
        Node(
            package='simple_action_cpp',
            executable='server_fibonacci',
            name='action_server',
            output='screen',
        ),
        # Second node
        Node(
            package='simple_action_cpp',
            executable='client_fibonacci',
            name='action_client',
            output='screen',
        ),
    ])
