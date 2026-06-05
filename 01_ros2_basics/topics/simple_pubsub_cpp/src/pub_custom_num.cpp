#include <chrono>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "simple_interfaces/msg/num.hpp"                                 


using namespace std::chrono_literals;

class SimplePublisher : public rclcpp::Node
{
public:
  SimplePublisher()
  : Node("simple_publisher"), counter_(0)
  {
    publisher_ = this->create_publisher<simple_interfaces::msg::Num>("topic", 10);  

    auto timer_callback = [this](){
      auto message = simple_interfaces::msg::Num();                                  
      message.num = this->counter_++;                                                     
      RCLCPP_INFO_STREAM(this->get_logger(), "Publishing: '" << message.num << "'");
      publisher_->publish(message);
    };
    timer_ = this->create_wall_timer(500ms, timer_callback);
  }

private:
  rclcpp::Publisher<simple_interfaces::msg::Num>::SharedPtr publisher_;     
  rclcpp::TimerBase::SharedPtr timer_;       
  size_t counter_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<SimplePublisher>());
  rclcpp::shutdown();
  return 0;
}