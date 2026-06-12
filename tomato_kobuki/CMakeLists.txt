cmake_minimum_required(VERSION 3.8)
project(tomato_kobuki)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

add_executable(turtle_joy_control src/turtle_joy.cpp)
add_executable(velocity_smoother_m src/velocity_smoother_matsuo.cpp)
add_executable(velocity_smoother src/velocity_smoother.cpp)
add_executable(twist_joy src/twist_joy_matsuo.cpp)

ament_target_dependencies(turtle_joy_control
  rclcpp
  std_msgs
  sensor_msgs
  geometry_msgs
)

ament_target_dependencies(velocity_smoother_m
  rclcpp
  std_msgs
  sensor_msgs
  geometry_msgs
)

ament_target_dependencies(velocity_smoother
  rclcpp
  std_msgs
  sensor_msgs
  geometry_msgs
)

ament_target_dependencies(twist_joy
  rclcpp
  std_msgs
  sensor_msgs
  geometry_msgs
)


install(TARGETS 
  turtle_joy_control
  velocity_smoother_m
  velocity_smoother
  twist_joy
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY
  launch/
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
