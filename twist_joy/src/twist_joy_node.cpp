#include <chrono>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "geometry_msgs/msg/twist.hpp"

using namespace std::chrono_literals;

class MinimalSubscriber : public rclcpp::Node
{
    public:
        MinimalSubscriber() : Node("twist_joy")
        {
            subscription_ = this ->create_subscription<sensor_msgs::msg::Joy>(
                "joy",10,std::bind(&MinimalSubscriber::topic_callback,this,std::placeholders::_1));

            publisher_ = this ->create_publisher<geometry_msgs::msg::Twist>("commands/velocity",10);//実機なら"commands/velocity"シミュなら"turtle1/cmd_vel"
            

        }
    private :
    void topic_callback(const sensor_msgs::msg::Joy::SharedPtr msg) const
    {
        auto message = geometry_msgs::msg::Twist();
        
        message.linear.x = msg->axes[1];
        message.angular.z = msg->axes[0];

        
        RCLCPP_INFO(this-> get_logger(),"Publishing-x: %f",message.linear.x );
        RCLCPP_INFO(this-> get_logger(),"Publishing-z: %f",message.angular.z);
        publisher_ ->publish(message);
    }

    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr subscription_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
    
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<MinimalSubscriber>());
    rclcpp::shutdown();
    return 0;
}