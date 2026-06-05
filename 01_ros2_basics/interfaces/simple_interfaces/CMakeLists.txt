cmake_minimum_required(VERSION 3.8)
project(simple_interfaces)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(rosidl_default_generators REQUIRED)

# convert the file definitions into C++/Python modules
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/CustomMsg.msg"
  "msg/Num.msg"
  "msg/Sphere.msg"
  "msg/AddressBook.msg"
  "srv/ConcatStrings.srv"
  "srv/AddThreeInts.srv"
  "action/MyCustomAction.action"
  "action/Fibonacci.action"
  DEPENDENCIES geometry_msgs # Add packages that above messages depend on
)

add_executable(publish_address_book src/publish_address_book.cpp)
ament_target_dependencies(publish_address_book rclcpp)

install(TARGETS
  publish_address_book
  DESTINATION lib/${PROJECT_NAME})

# to use the messages generated in the same package 
rosidl_get_typesupport_target(cpp_typesupport_target
  ${PROJECT_NAME} rosidl_typesupport_cpp)
target_link_libraries(publish_address_book "${cpp_typesupport_target}")

ament_export_dependencies(rosidl_default_runtime)

ament_package()


