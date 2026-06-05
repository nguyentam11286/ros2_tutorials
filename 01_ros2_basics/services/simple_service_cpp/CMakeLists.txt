cmake_minimum_required(VERSION 3.8)
project(simple_service_cpp)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
# find_package(<dependency> REQUIRED)
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(example_interfaces REQUIRED)
find_package(simple_interfaces REQUIRED)

# add executables
add_executable(server_add_two_ints src/server_add_two_ints.cpp)
ament_target_dependencies(server_add_two_ints rclcpp example_interfaces)
add_executable(client_add_two_ints src/client_add_two_ints.cpp)
ament_target_dependencies(client_add_two_ints rclcpp example_interfaces)

add_executable(server_add_three_ints src/server_add_three_ints.cpp)
ament_target_dependencies(server_add_three_ints rclcpp simple_interfaces)
add_executable(client_add_three_ints src/client_add_three_ints.cpp)
ament_target_dependencies(client_add_three_ints rclcpp simple_interfaces)

add_executable(server_concat_strings src/server_concat_strings.cpp)
ament_target_dependencies(server_concat_strings rclcpp simple_interfaces)
add_executable(client_concat_strings src/client_concat_strings.cpp)
ament_target_dependencies(client_concat_strings rclcpp simple_interfaces)

# install the generated executbles
install(TARGETS
  server_add_two_ints
  client_add_two_ints
  server_add_three_ints
  client_add_three_ints
  server_concat_strings
  client_concat_strings
  DESTINATION lib/${PROJECT_NAME}/
)

install(
  DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}/
)

ament_package()
