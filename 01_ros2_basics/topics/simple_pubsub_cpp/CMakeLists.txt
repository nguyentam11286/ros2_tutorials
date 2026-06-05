cmake_minimum_required(VERSION 3.8)
project(simple_pubsub_cpp)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(simple_interfaces REQUIRED)

# add executables
add_executable(pub_string src/pub_string.cpp)
ament_target_dependencies(pub_string rclcpp std_msgs)
add_executable(sub_string src/sub_string.cpp)
ament_target_dependencies(sub_string rclcpp std_msgs)

add_executable(pub_custom_num src/pub_custom_num.cpp)
ament_target_dependencies(pub_custom_num rclcpp std_msgs simple_interfaces)
add_executable(sub_custom_num src/sub_custom_num.cpp)
ament_target_dependencies(sub_custom_num rclcpp std_msgs simple_interfaces)

add_executable(pub_custom_msg src/pub_custom_msg.cpp)
ament_target_dependencies(pub_custom_msg rclcpp std_msgs simple_interfaces)
add_executable(sub_custom_msg src/sub_custom_msg.cpp)
ament_target_dependencies(sub_custom_msg rclcpp std_msgs simple_interfaces)

# install the generated executbles
install(TARGETS
  pub_string
  sub_string
  pub_custom_num
  sub_custom_num
  pub_custom_msg
  sub_custom_msg
  DESTINATION lib/${PROJECT_NAME}/
)

install(
  DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}/
)

ament_package()
