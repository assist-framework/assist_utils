#pragma once

#include <rclcpp/rclcpp.hpp>

namespace sofa::ros2qt {

extern void createNode(std::string name);

extern std::shared_ptr<rclcpp::Node> getNode();


}
