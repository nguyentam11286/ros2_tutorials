# 02_ROS2_URDF
## References
[1]. [ROS 2 Documentation: Jazzy](https://docs.ros.org/en/jazzy/Tutorials/Beginner-Client-Libraries/Pluginlib.html#id4) \
[2]. [Packt - Mastering ROS 2 for Robotics Programming - 4th Edition](https://www.packtpub.com/en-us/product/mastering-ros-2-for-robotics-programming-9781836209003?srsltid=AfmBOorqNpedHSdiOocK_9B2SJ_IdD84xeW66jbVM-LhNusqWi7KsB69)

## Prequisisites
```bash
# installing packages
sudo apt install -y ros-${ROS_DISTRO}-urdf-tutorial
```
## simple_description
```bash
# parsing URDF file and show the kinematic chain of the robot
check_urdf simple_robot.urdf

# visualizing URDF links & joint in tree structure
urdf_to_graphiz simple_robot.urdf
evince simple_robot.pdf

# visualizing URDF file in RViz (note: set Fixed Frame to world)
ros2 launch urdf_tutorial display.launch.py model:=$PWD/simple_robot.urdf
```
## rrbot_description
A template robot description package.
```bash
# convert xacro to urdf
xacro rrbot.urdf.xacro -o rrbot.urdf
ros2 run xacro xacro rrbot.urdf.xacro -o rrbot.urdf

# visualize URDF file in RViz 
ros2 launch rrbot_description rrbot.launch.py
```
## rosbot_description
```bash
# visualize URDF file in RViz 
ros2 launch rosbot_description display.launch.py
```
## Other Robot Descriptions
[1]. [Official ROS 2 URDF Tutorials](https://docs.ros.org/en/jazzy/Tutorials/Intermediate/URDF/URDF-Main.html)
```bash
# install description package and visualize the robot model
sudo apt install -y ros-${ROS_DISTRO}-urdf_tutorial
ros2 launch urdf_tutorial display.launch.py model:=$PWD/08-macroed.urdf.xacro
```
[2]. [Universal Robot](https://www.universal-robots.com)
```bash
# install description package and visualize the robot model
# robot types: ur3, ur3e, ur5, ur5e, ur10, ur10e, ur16e, ur20, and ur30
sudo apt install -y ros-${ROS_DISTRO}-ur-description
ros2 launch ur_description view_ur.launch.py ur_type:=ur30
```
[3]. [TurtleBot4](https://clearpathrobotics.com/turtlebot-4/)
```bash
# install description package and visualize the robot model
sudo apt install -y ros-${ROS_DISTRO}-turtlebot4-description
cd /opt/ros/${ROS_DISTRO}/share/turtlebot4_description/urdf/standard/
ros2 launch urdf_tutorial display.launch.py model:=$PWD/turtlebot4.urdf.xacro
```
[4]. [Leo Rover](https://www.leorover.tech)
```bash
# install description package and visualize the robot model
sudo apt install -y ros-jazz-leo-description
cd /opt/ros/${ROS_DISTRO}/share/leo_description/urdf/
ros2 launch urdf_tutorial display.launch.py model:=$PWD/leo.urdf.xacro
```