#include <chrono>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"

using namespace std::chrono_literals;

class MinimalSubscriber : public rclcpp::Node
{
    public:
        MinimalSubscriber() : Node("minimal_subscriber")
        {
            subscription_ = this ->create_subscription<std_msgs::msg::Int32>(
                "inttopic",10,std::bind(&MinimalSubscriber::topic_callback,this,std::placeholders::_1));

        }
    private :
    void topic_callback(const std_msgs::msg::Int32::SharedPtr msg) const
    {
        if (msg->data>0)
        {
            RCLCPP_INFO(this-> get_logger(),"I heard: %d",msg->data );
            RCLCPP_INFO(this-> get_logger(),"we got 1" );
        }else{
            RCLCPP_INFO(this-> get_logger(),"I heard: %d",msg->data );
            RCLCPP_INFO(this-> get_logger(),"we got 0" );
        }
        
    }

    rclcpp::Subscription<std_msgs::msg::Int32>::SharedPtr subscription_;
    size_t count_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<MinimalSubscriber>());
    rclcpp::shutdown();
    return 0;
}