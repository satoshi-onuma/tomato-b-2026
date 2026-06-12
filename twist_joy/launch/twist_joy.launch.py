from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():


    joy = Node(
        package='joy',
        executable='joy_node',
        name='joy_node'
    )

    twist = Node(
        package='twist_joy',
        executable='twist_joy_node',
        name='twist_joy'
    )
    smoother = Node(
         package='twist_joy',
        executable='velocity_smoother',
        name='velocity_smoother'
    )


    return LaunchDescription([
        joy,
        twist,
        smoother
    ])
     
#実行方法
#ros2 launch twist_joy twist_joy.launch.py
#ros2 run turtlesim turtlesim_node シミュレーション用
#ros2 ros2 launch kobuki_node kobuki_node-launch.py 実機用