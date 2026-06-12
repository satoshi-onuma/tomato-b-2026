tomato_b_team

//モータの駆動
ros2 launch tomato_arm_ik joy_position.launch.py 

//kobuki
ros2 launch kobuki_node kobuki_node-launch.py 
ros2 run joy joy_node
ros2 run tomato_kobuki twist_joy
ros2 run tomato_kobuki velocity_smoother

//camera
ros2 launch tomato_camera_pkg dual_camera.launch.py


-------------------------------------------------
//local
ros2 run joy joy_node
rqt

//remote
////kobuki立ち上げ
ros2 launch kobuki_node kobuki_node-launch.py 
ros2 run joy joy_node
ros2 run tomato_kobuki twist_joy
ros2 run tomato_kobuki velocity_smoother
////hand立ち上げ
ros2 launch tomato_arm_ik joy_position.launch.py 
////camera立ち上げ
ros2 launch tomato_camera_pkg dual_camera.launch.py


