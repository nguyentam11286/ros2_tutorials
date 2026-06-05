// standard C++ headers (placeholder, smart pointers)
#include <functional>
#include <memory>

// header for ROS 2 dependencies
#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>


using std::placeholders::_1;

// creates the node class inheritis from rclcpp::Node
class SimpleSubscriber : public rclcpp::Node
{
public:
  // creates constructor, initializes node name
  SimpleSubscriber() 
  : Node("simple_subscriber")
  {
    subscription_ = create_subscription<std_msgs::msg::String>(
      "chatter", 10, std::bind(&SimpleSubscriber::msgCallback, this, _1));
  }

private:
  // declares subscription
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;

  // declares callback function
  void msgCallback(const std_msgs::msg::String &msg) const
  {
    RCLCPP_INFO_STREAM(this->get_logger(), "I heard: " << msg.data.c_str());
  }
};


int main(int argc, char * argv[])
{
  // Initialize the resources needed by the middleware and the client library
  rclcpp::init(argc, argv);

  // Execute the callback function
  rclcpp::spin(std::make_shared<SimpleSubscriber>());

  // Shut down the ROS 2 node and cleans up its resources
  rclcpp::shutdown();
  return 0;
}