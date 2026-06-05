import launch
from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        # First node
        Node(
            package='simple_service_cpp',
            executable='server_concat_strings',
            name='service_server',
            output='screen',
        ),
        # Second node
        Node(
            package='simple_service_cpp',
            executable='client_concat_strings',
            name='service_client',
            output='screen',
        ),
    ])
