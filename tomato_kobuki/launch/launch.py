from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    pub = Node(
        package = 'tomato_kobuki'
        excutable = 'twist_joy'
        name ='twist_joy'
    )

    sub = Node(
        package = 'tomato_kobuki'
        excutable = 'velocity_smoother'
        name = 'velocity_smoother'
    )

    return LaunchDescription([
        pub,
        sub
    ])