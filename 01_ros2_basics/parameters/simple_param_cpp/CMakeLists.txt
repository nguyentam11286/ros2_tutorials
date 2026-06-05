cmake_minimum_required(VERSION 3.8)
project(simple_param_cpp)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(simple_interfaces REQUIRED)

# add executables
add_executable(node_string_params src/node_string_params.cpp)
ament_target_dependencies(node_string_params rclcpp std_msgs)

add_executable(pub_custom_msg_params src/pub_custom_msg_params.cpp)
ament_target_dependencies(pub_custom_msg_params rclcpp std_msgs simple_interfaces)
add_executable(sub_custom_msg src/sub_custom_msg.cpp)
ament_target_dependencies(sub_custom_msg rclcpp std_msgs simple_interfaces)

# install the generated executbles
install(TARGETS
  node_string_params
  pub_custom_msg_params
  sub_custom_msg
  DESTINATION lib/${PROJECT_NAME}/
)

install(
  DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}/
)
ament_package()
