// standard C++ headers (time, smart pointers, string)
#include <chrono>
#include <memory>
#include <string>

// header for ROS 2 dependencies
#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>


using namespace std::chrono_literals;

// creates the node class inheritis from rclcpp::Node
class SimplePublisher : public rclcpp::Node
{
public:
  // creates constructor, initializes node name and counter_ to 0
  SimplePublisher() 
  : Node("simple_publisher"), counter_(0)
  {
    // creates publisher with message type and topic name
    // the required queue size to limit messages in the event of a backup
    publisher_ = create_publisher<std_msgs::msg::String>("chatter", 10);

    // timer_ is initialized causes the timer_callback function to be executed 
    timer_ = create_wall_timer(1s, std::bind(&SimplePublisher::timerCallback, this));
    RCLCPP_INFO(get_logger(), "Publishing at 1 Hz");
  }

  // create a callback function
  void timerCallback()
  {
    auto message = std_msgs::msg::String();
    message.data = "Hello ROS 2 - counter:" + std::to_string(counter_++);
    RCLCPP_INFO(get_logger(), "Message: %s", message.data.c_str());
    publisher_->publish(message);
  }

private:
  // declares publisher
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  unsigned int counter_;
};


int main(int argc, char* argv[])
{
  // Initialize the resources needed by the middleware and the client library
  rclcpp::init(argc, argv);

  // Execute the callback function
  auto node = std::make_shared<SimplePublisher>();
  rclcpp::spin(node);

  // Shut down the ROS 2 node and cleans up its resources
  rclcpp::shutdown();
  return 0;
}