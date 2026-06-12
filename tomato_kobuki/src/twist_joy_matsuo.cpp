#include <memory>
#include <iostream>
#include <cmath>
#include <chrono>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "geometry_msgs/msg/twist.hpp"

//実行方法
// ros2 launch twist_joy twist_joy.launch.py
// ros2 run turtlesim turtlesim_node シミュレーション用
// ros2 launch kobuki_node kobuki_node-launch.py 実機用

using namespace std::chrono_literals;
using std::placeholders::_1;

class MinimalSubscriber : public rclcpp::Node
{
public:
  MinimalSubscriber() : Node("twist_joy")
  {
    subscription_ = this->create_subscription<sensor_msgs::msg::Joy>(
      "joy", 10, std::bind(&MinimalSubscriber::topic_callback, this, _1));
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("velocity", 10);
    //実機用
    // publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/commands/velocity", 10);
    timer_ = this->create_wall_timer(20ms, std::bind(&MinimalSubscriber::timer_callback, this));
  }

private:
  void topic_callback(const sensor_msgs::msg::Joy::SharedPtr msg)
  {
    right_y = msg->axes[3];
    right_x = msg->axes[2];

  if(std::fabs(right_y) <= 0.1f){
    right_y = 0.0f;
  }

  if(std::fabs(right_x) <= 0.1f){
    right_x = 0.0f;
  }
  }
  
  void timer_callback(){
    control_speed_x = -right_y;
    control_turn_speed = right_x;

    auto message = geometry_msgs::msg::Twist();
    message.linear.x = control_speed_x;
    message.linear.y = 0.0f;
    message.linear.z = 0.0f;
    message.angular.x = 0.0f;
    message.angular.y = 0.0f;
    message.angular.z = control_turn_speed;
    publisher_->publish(message);
  }
  float right_y = 0;
  float right_x = 0;
  float control_turn_speed = 0;
  float control_speed_x = 0;

  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
  rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MinimalSubscriber>());
  rclcpp::shutdown();
  return 0;
}

