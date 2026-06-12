from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    pub = Node(
        package = 'tomato_kobuki',
        executable = 'twist_joy',
        name ='twist_joy'
    )

    sub = Node(
        package = 'tomato_kobuki',
        executable = 'velocity_smoother',
        name = 'velocity_smoother'
    )

    return LaunchDescription([
        pub,
        sub
    ])