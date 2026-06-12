from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    pub = Node(
        package = "my_pubsub_pkg",
        executable = "talker",
        name = "talker",
        namespace = "class1",
        remappings = [("inttopic","number")]
    )
    sub = Node(
        package = "my_pubsub_pkg",
        executable = "listener",
        name = "listener",
        namespace = "class2"
    )
    return LaunchDescription([
        pub,sub
    ])