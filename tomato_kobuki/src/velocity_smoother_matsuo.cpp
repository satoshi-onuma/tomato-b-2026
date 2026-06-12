#include <memory>
#include <iostream>
#include <cmath>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"


//実行方法
// ros2 launch twist_joy twist_joy.launch.py
// ros2 run turtlesim turtlesim_node シミュレーション用
// ros2 launch kobuki_node kobuki_node-launch.py 実機用

using std::placeholders::_1;

class velocitySmoother : public rclcpp::Node
{
public:
  velocitySmoother() : Node("velocity_smoother")
  {
    subscription_ = this->create_subscription<geometry_msgs::msg::Twist>(
      "velocity", 10, std::bind(&velocitySmoother::topic_callback, this, _1));
    //シミュレーション用
    // publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
    //実機用
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/commands/velocity", 10);
  }

private:
  void topic_callback(const geometry_msgs::msg::Twist::SharedPtr msg)
  //sharedPtrはポインタの印　メモリの節約のため　ここを実体のものにしても良いが無駄が多い
  {
    control = msg->linear.x;
    turn = msg->angular.z;

    if(control > 0.0f){//加速
      x_speed += 0.1f;
    }
    else if(control < 0.0f){//加速
      x_speed -= 0.1f;
    }
    else{//減速、停止
      if(x_speed > 0.0f){
        x_speed -= 0.2f;
        if(x_speed < 0.0f){
          x_speed = 0.0f;
        }
      } 
      else if (x_speed < 0.0f){
        x_speed += 0.2f;
        if(x_speed > 0.0f){
          x_speed = 0.0f;
        }
      }
      else{
        x_speed = 0.0f;
      }
    }
    if(x_speed > max_x_speed){//上限
      x_speed = max_x_speed;
    }

    if(x_speed < -max_x_speed){//下限
      x_speed = -max_x_speed;
    }
    control_speed_x = 1.0 * x_speed /max_x_speed;



    if(turn > 0.0f){//加速
      turn_speed += 0.2f;
    }
    else if(turn < 0.0f){//加速
      turn_speed -= 0.2f;
    }
    else{//減速、停止
      if(turn_speed > 0.0f){
        turn_speed -= 0.4f;
        if(turn_speed < 0.0f){
          turn_speed = 0.0f;
        }
      } 
      else if (turn_speed < 0.0f){
        turn_speed += 0.4f;
        if(turn_speed > 0.0f){
          turn_speed = 0.0f;
        }
      }
      else{
        turn_speed = 0.0f;
      }
    }
    if(turn_speed > max_turn_speed){//上限
      turn_speed = max_turn_speed;
    }

    if(turn_speed < -max_turn_speed){//下限
      turn_speed = -max_turn_speed;
    }
    control_turn_speed = 1.0 * turn_speed /max_turn_speed;

    auto message = geometry_msgs::msg::Twist();
    message.linear.x = control_speed_x;
    message.linear.y = 0.0f;
    message.linear.z = 0.0f;
    message.angular.x = 0.0f;
    message.angular.y = 0.0f;
    message.angular.z = control_turn_speed;
    publisher_->publish(message);
    // RCLCPP_INFO(this->get_logger(),
    //     "left_y=%f right_x=%f x_speed=%f linear=%f turn_speed=%f angular=%f",
    //     control,
    //     turn,
    //     x_speed,
    //     control_speed_x,
    //     turn_speed,
    //     control_turn_speed
    // );
     
  }
  
  float control = 0.0f;
  float turn = 0.0f;
  float x_speed = 0.0f;
  float turn_speed = 0.0f;
  float control_turn_speed = 0.0f;
  float control_speed_x = 0.0f;
  float max_x_speed = 20.0f;
  float max_turn_speed = 20.0f;

  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<velocitySmoother>());
  rclcpp::shutdown();
  return 0;
}

