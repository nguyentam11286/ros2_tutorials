#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "simple_interfaces/msg/num.hpp"                    


class SimpleSubscriber : public rclcpp::Node
{
public:
  SimpleSubscriber()
  : Node("simple_subscriber")
  {
    auto topic_callback = [this](const simple_interfaces::msg::Num & msg){     
      RCLCPP_INFO_STREAM(this->get_logger(), "I heard: '" << msg.num << "'");   
    };
    subscription_ = this->create_subscription<simple_interfaces::msg::Num>(    
      "topic", 10, topic_callback);
  }

private:
  rclcpp::Subscription<simple_interfaces::msg::Num>::SharedPtr subscription_;  
};


int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<SimpleSubscriber>());
  rclcpp::shutdown();
  return 0;
}