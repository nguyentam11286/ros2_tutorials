#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "simple_interfaces/msg/custom_msg.hpp"


class PublisherNode : public rclcpp::Node 
{
public:
    PublisherNode() 
    : Node("publisher_node_params") 
    {
        this->declare_parameter<std::string>("custom_string", "Hello World");
        this->declare_parameter<int>("custom_number", 42);

        // QoS profiles for both publishers
        // History QoS (Keep last 10 messages)
        // Reliability QoS (reliable communication)
        // Durability QoS (message remains available to late subscribers)
        auto qos_profile = rclcpp::QoS(rclcpp::KeepLast(10)).reliable().transient_local(); 

        publisher_ = this->create_publisher<std_msgs::msg::String>("std_string_topic", qos_profile);
        custom_publisher_ = this->create_publisher<simple_interfaces::msg::CustomMsg>("custom_topic", qos_profile);

        timer_ = this->create_wall_timer(
            std::chrono::seconds(1), std::bind(&PublisherNode::publish_messages, this));
    }

private:
    void publish_messages() 
    {
        auto string_msg = std_msgs::msg::String();
        string_msg.data = "Hello, world!";
        RCLCPP_INFO(this->get_logger(), "Publishing: '%s'", string_msg.data.c_str());
        publisher_->publish(string_msg);

        std::string custom_string_param;
        int custom_number_param;
        
        this->get_parameter("custom_string", custom_string_param);
        this->get_parameter("custom_number", custom_number_param);

        auto custom_msg = simple_interfaces::msg::CustomMsg();
        custom_msg.data = custom_string_param;  
        custom_msg.number = custom_number_param;

        RCLCPP_INFO(this->get_logger(), "Publishing custom message: data='%s', number=%d", 
            custom_msg.data.c_str(), custom_msg.number);
        custom_publisher_->publish(custom_msg);

        this->set_parameter(rclcpp::Parameter("custom_string", "Hello String"));
        this->set_parameter(rclcpp::Parameter("custom_number", 42));
    }

    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
    rclcpp::Publisher<simple_interfaces::msg::CustomMsg>::SharedPtr custom_publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char *argv[]) 
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<PublisherNode>());
    rclcpp::shutdown();
    return 0;
}

