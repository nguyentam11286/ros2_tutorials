#include <functional>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "simple_interfaces/msg/custom_msg.hpp"


class SubscriberNode : public rclcpp::Node 
{
public:
    SubscriberNode() 
    : Node("subscriber_node") 
    {
        // QoS profiles for both publishers
        // History QoS (Keep last 10 messages)
        // Reliability QoS (reliable communication)
        // Durability QoS (message remains available to late subscribers)
        auto qos_profile = rclcpp::QoS(rclcpp::KeepLast(10)).reliable().transient_local(); 

        string_subscription_ = this->create_subscription<std_msgs::msg::String>(
            "std_string_topic", qos_profile, 
            std::bind(&SubscriberNode::string_callback, this, std::placeholders::_1)
        );

        custom_subscription_ = this->create_subscription<simple_interfaces::msg::CustomMsg>(
            "custom_topic", qos_profile, 
            std::bind(&SubscriberNode::custom_msg_callback, this, std::placeholders::_1)
        );
    }

private:
    void string_callback(const std_msgs::msg::String::SharedPtr msg) 
    {
        RCLCPP_INFO(this->get_logger(), "Received: '%s'", msg->data.c_str());
    }

    void custom_msg_callback(const simple_interfaces::msg::CustomMsg::SharedPtr msg) 
    {
        RCLCPP_INFO(this->get_logger(), "Received custom message: data='%s', number=%d", 
            msg->data.c_str(), msg->number);
    }

    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr string_subscription_;
    rclcpp::Subscription<simple_interfaces::msg::CustomMsg>::SharedPtr custom_subscription_;
};


int main(int argc, char *argv[]) 
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<SubscriberNode>());
    rclcpp::shutdown();
    return 0;
}

