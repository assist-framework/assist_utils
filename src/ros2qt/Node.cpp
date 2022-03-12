#include <ros2qt/Node.h>
#include <chrono>
#include <mutex>

namespace sofa::ros2qt {

//static std::mutex s_mutex;
static std::shared_ptr<rclcpp::Node> s_node;

std::shared_ptr<rclcpp::Node> getNode() {
    return s_node;
}

void createNode(std::string name) {
    s_node = std::make_shared<rclcpp::Node>(name);
}




}
