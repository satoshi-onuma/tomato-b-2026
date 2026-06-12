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

//時間を書きやすくする
using namespace std::chrono_literals;
using std::placeholders::_1;

class MinimalSubscriber : public rclcpp::Node
{
public:
  MinimalSubscriber() : Node("twist_joy")
  {
    subscription_ = this->create_subscription<sensor_msgs::msg::Joy>(
      "joy", 10, std::bind(&MinimalSubscriber::topic_callback, this, _1));
    //シミュレーション用
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("velocity", 10);
    //実機用
    // publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/commands/velocity", 10);

    timer_ = this->create_wall_timer(20ms, std::bind(&MinimalSubscriber::timer_callback, this));
    
  }

private:
  void topic_callback(const sensor_msgs::msg::Joy::SharedPtr msg)
  //sharedPtrはポインタの印　メモリの節約のため　ここを実体のものにしても良いが無駄が多い
  {
    forward = msg->axes[5];
    float turn_left = msg->buttons[4];
    float turn_right = msg->buttons[5];
    
    if (turn_left == turn_right){
      turn = 0.0f;
    }
    else if(turn_right == 1.0f){
      turn = -1.0f;
    }
    else if(turn_left == 1.0f){
      turn = 1.0f;
    }
    else {
      turn = 0.0f;
    }

    if(std::fabs(forward) <= 0.1f){
      forward = 0.0f;
    }

    // if(std::fabs(turn) <= 0.1f){
    //   turn = 0.0f;
    // }
  }
  
  void timer_callback(){
    control_speed_x = forward;
    control_turn_speed = turn;

    auto message = geometry_msgs::msg::Twist();
    message.linear.x = control_speed_x;
    message.linear.y = 0.0f;
    message.linear.z = 0.0f;
    message.angular.x = 0.0f;
    message.angular.y = 0.0f;
    message.angular.z = control_turn_speed;
    publisher_->publish(message);
    
  }

  float forward = 0;
  float turn = 0;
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

