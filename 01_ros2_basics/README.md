# 01_ROS2_BASICS

## References
[1]. [ROS 2 Documentation: Jazzy](https://docs.ros.org/en/jazzy/Tutorials/Beginner-Client-Libraries/Pluginlib.html#id4) \
[2]. [Packt - Mastering ROS 2 for Robotics Programming - 4th Edition](https://www.packtpub.com/en-us/product/mastering-ros-2-for-robotics-programming-9781836209003?srsltid=AfmBOorqNpedHSdiOocK_9B2SJ_IdD84xeW66jbVM-LhNusqWi7KsB69)

## Creating & Building Packages
```bash
cd ~/ros2_ws/src/tutorials/01_ros2_basics
ros2 pkg create <package_name> --build-type ament_cmake \
--dependencies rclcpp <depend2> <depend3>

ros2 pkg create <package_name> --build-type ament_python \
--dependencies rclpy <depend2> <depend3>

cd ~/ros2_ws && rosdep install -i --from-path src --rosdistro $ROSDISTRO -y
colcon build --packages-select <package1> <package2> <package3>

source ~/ros2_ws/install/setup.bash
```

## Interfaces
#### simple_interfaces
```bash
source ~/ros2_ws/install/setup.bash
ros2 run simple_interfaces publish_address_book 
```

## Topics
#### simple_pubsub_cpp
```bash
ros2 pkg create simple_pubsub_cpp --build-type ament_cmake \
--dependencies rclcpp std_msgs simple_interfaces

ros2 run simple_pubsub_cpp pub_string
ros2 run simple_pubsub_cpp sub_string
ros2 run simple_pubsub_cpp pub_custom_num
ros2 run simple_pubsub_cpp sub_custom_num
ros2 run simple_pubsub_cpp pub_custom_msg
ros2 run simple_pubsub_cpp sub_custom_msg

ros2 launch simple_pubsub_cpp pubsub_custom_msg.launch.py
```

#### simple_pubsub_py
```bash
ros2 pkg create simple_pubsub_py --build-type ament_python \
--dependencies rclpy std_msgs simple_interfaces
...
```

## Services
#### simple_service_cpp
```bash
ros2 pkg create simple_service_cpp --build-type ament_cmake \
--dependencies rclcpp example_interfaces simple_interfaces

ros2 run simple_service_cpp server_add_two_ints 
ros2 run simple_service_cpp client_add_two_ints 2 3
ros2 run simple_service_cpp server_add_three_ints
ros2 run simple_service_cpp client_add_three_ints 2 3 1
ros2 run simple_service_cpp server_concat_strings
ros2 run simple_service_cpp client_concat_strings

ros2 launch simple_service_cpp service_concat_strings.launch.py
```

#### simple_service_py
```bash
ros2 pkg create simple_service_py --build-type ament_python \
--dependencies rclpy example_interfaces simple_interfaces
...
```

## Actions
#### simple_action_cpp
```bash
ros2 pkg create simple_action_cpp --build-type ament_cmake \
--dependencies rclcpp simple_interfaces

ros2 run simple_action_cpp server_counting
ros2 run simple_action_cpp client_counting
ros2 run simple_action_cpp server_fibonacci
ros2 run simple_action_cpp client_fibonacci

ros2 launch simple_action_cpp action_counting.launch.py
ros2 launch simple_action_cpp action_fibonacci.launch.py
```

#### simple_action_py
```bash
ros2 pkg create simple_action_py --build-type ament_python \
--dependencies rclpy simple_interfaces
...
```

## Parameters
#### simple_param_cpp
```bash
ros2 pkg create simple_param_cpp --build-type ament_cmake \
--dependencies rclpy rcl_interfaces

ros2 run simple_param_cpp pub_custom_msg_params
ros2 run simple_param_cpp sub_custom_msg
ros2 param list
ros2 param set /publisher_node_params custom_string "Test"
ros2 param set /publisher_node_params custom_number 20

ros2 run simple_param_cpp node_string_params
ros2 param list
ros2 param set /param_node my_parameter earth

ros2 launch simple_param_cpp pubsub_custom_msg_params.launch.py
ros2 param list
ros2 param set /publisher_node custom_string "Test"
ros2 param set /publisher_node custom_number 20

ros2 launch simple_param_cpp node_string_params.launch.py
ros2 param list
ros2 param set /param_node my_parameter earth
```

#### simple_param_py
```bash
ros2 pkg create simple_param_py --build-type ament_python \
--dependencies rclpy rcl_interfaces
...
```

#### param_event_handler_cpp
```bash
ros2 pkg create param_event_handler_py --build-type ament_cmake \
--dependencies rclcpp rcl_interfaces

ros2 run param_event_handler_cpp param_event_handler
ros2 run demo_nodes_cpp parameter_blackboard
ros2 param list
ros2 param set /node_with_parameters an_int_param 43
ros2 param set /parameter_blackboard a_double_param 3.45
ros2 param set /node_with_parameters another_double_param 4.4

ros2 run param_event_handler_cpp param_on_set_handler
ros2 param list
ros2 param set /simple_node_with_parameter simple_int_param 29
ros2 param set /simple_node_with_parameter simple_string_param "Happy"
```

#### param_event_handler_py
```bash
ros2 pkg create param_event_handler_py --build-type ament_python \
--dependencies rclpy
...
```

## Plugins
#### polygon base & polygon plugins
```bash
ros2 pkg create polygon_base --build-type ament_cmake --license Apache-2.0 \
--dependencies pluginlib --node-name area_node

ros2 pkg create polygon_plugins --build-type ament_cmake --license Apache-2.0 \
--dependencies polygon_base pluginlib --library-name polygon_plugins

ros2 plugin list
ros2 pkg plugins polygon_base
ros2 run polygon_base area_node
```
























\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
<!-------------------------------------------------------------------------------------------------->
## PUBSUB_TUTORIAL_PY
```bash
# build package
ros2 pkg create pubsub_tutorial_py --build-type ament_python --dependencies rclpy std_msgs interface_tutorial
cd ~/ros2_ws && rosdep install -i --from-path src --rosdistro jazzy -y
colcon build --packages-select pubsub_tutorial_py
source ~/ros2_ws/install/setup.bash

# run nodes
ros2 run pubsub_tutorial_py pub_string
ros2 run pubsub_tutorial_py sub_string
ros2 run pubsub_tutorial_py pub_custom_num
ros2 run pubsub_tutorial_py sub_custom_num
```
<!-------------------------------------------------------------------------------------------------->
## SERVICE_TUTORIAL_PY
```bash
# build package
ros2 pkg create service_tutorial_py --build-type ament_python --dependencies rclpy example_interfaces interface_tutorial
cd ~/ros2_ws && rosdep install -i --from-path src --rosdistro jazzy -y
colcon build --packages-select service_tutorial_py
source ~/ros2_ws/install/setup.bash

# run nodes
ros2 run service_tutorial_py server_add_two_ints 
ros2 run service_tutorial_py client_add_two_ints 2 3
ros2 run service_tutorial_py server_add_three_ints
ros2 run service_tutorial_py client_add_three_ints 2 3 1
```
<!-------------------------------------------------------------------------------------------------->
## ACTION_TUTORIAL_PY
```bash
# build package
ros2 pkg create action_tutorial_py --build-type ament_python --dependencies rclpy interface_tutorial
cd ~/ros2_ws && rosdep install -i --from-path src --rosdistro jazzy -y
colcon build --packages-select action_tutorial_py
source ~/ros2_ws/install/setup.bash

# run nodes
python3 server_fibonacci.py
python3 client_fibonacci.py
ros2 action send_goal --feedback fibonacci interface_tutorial/action/Fibonacci "{order: 5}"
```
<!-------------------------------------------------------------------------------------------------->
## PARAM_TUTORIAL_PY
```bash
# build package
ros2 pkg create param_tutorial_py --build-type ament_python --dependencies rclpy rcl_interfaces
cd ~/ros2_ws && rosdep install -i --from-path src --rosdistro jazzy -y
colcon build --packages-select param_tutorial_py
source ~/ros2_ws/install/setup.bash

# run nodes
ros2 run param_tutorial_py node_string_params
ros2 param list
ros2 param set /param_node my_parameter earth

ros2 launch param_tutorial_py node_string_params.launch.py
```
<!-------------------------------------------------------------------------------------------------->
## PARAM_EVENT_HANDLER_PY
```bash
# build package
ros2 pkg create param_event_handler_py --build-type ament_python --dependencies rclpy
cd ~/ros2_ws && rosdep install -i --from-path src --rosdistro jazzy -y
colcon build --packages-select param_event_handler_py
source ~/ros2_ws/install/setup.bash

# run nodes
ros2 run param_event_handler_py param_event_handler
ros2 run demo_nodes_cpp parameter_blackboard
ros2 param list
ros2 param set node_with_parameters an_int_param 43
ros2 param set parameter_blackboard a_double_param 3.45
ros2 param set node_with_parameters another_double_param 4.4
```
<!-------------------------------------------------------------------------------------------------->
## URDF_TUTORIAL *
```bash
# install required package
sudo apt install \
ros-jazzy-urdf-launch \
ros-jazzy-joint-state-publisher \
ros-jazzy-joint-state-publisher-gui \

# build package
git clone https://github.com/ros/urdf_tutorial.git -b ros2
cd ~/ros2_ws && rosdep install -i --from-path src --rosdistro jazzy -y
colcon build --packages-select urdf_tutorial
source ~/ros2_ws/install/setup.bash

# for robot visualization (read the urdf file)
ros2 launch urdf_tutorial display.launch.py model:=urdf/01-myfirst.urdf
ros2 launch urdf_tutorial display.launch.py model:=urdf/02-multipleshapes.urdf
ros2 launch urdf_tutorial display.launch.py model:=urdf/03-origins.urdf
ros2 launch urdf_tutorial display.launch.py model:=urdf/04-materials.urdf
ros2 launch urdf_tutorial display.launch.py model:=urdf/05-visual.urdf
```
<!-------------------------------------------------------------------------------------------------->
## URDF_SIM_TUTORIAL *
```bash
# install required package
sudo apt install \
ros-jazzy-gazebo-ros-pkgs \
ros-jazzy-gazebo-ros

# build package
git clone https://github.com/ros/urdf_sim_tutorial.git -b ros2
cd ~/ros2_ws && rosdep install -i --from-path src --rosdistro jazzy -y
colcon build --packages-select urdf_sim_tutorial
source ~/ros2_ws/install/setup.bash

# run nodes
```
<!-------------------------------------------------------------------------------------------------->