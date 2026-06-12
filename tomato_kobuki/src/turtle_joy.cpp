#include <chrono>
#include <functional>
#include <memory>
#include <string>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "geometry_msgs/msg/twist.hpp"

using std::placeholders::_1;
using namespace std::chrono_literals;

class TurtleJoy : public rclcpp::Node
{
public:
    TurtleJoy() : Node("turtle_joy_control")
    {
        publisher = this->create_publisher<geometry_msgs::msg::Twist>("turtle1/cmd_vel", 10);
        subscriber = this->create_subscription<sensor_msgs::msg::Joy>("joy", 10, std::bind(&TurtleJoy::joy_callback, this, _1));
        // timer = this->create_wall_timer(500ms, std::bind(&TurtleJoy::timer_callback, this));
    }
private:
    geometry_msgs::msg::Twist vel;
    void joy_callback(const sensor_msgs::msg::Joy &msg){
        vel.linear.x = msg.axes[0];
        vel.linear.y = msg.axes[1];
        vel.linear.z = msg.axes[2];
        vel.angular.x = msg.buttons[0];
        vel.angular.y = msg.buttons[1];
        vel.angular.z = msg.buttons[2];
        publisher -> publish(vel);
    }

    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher;
    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr subscriber;
};

int main(int argc, char * argv[]){
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<TurtleJoy>());
    rclcpp::shutdown();
    return 0;
}
