#include <ros/ros.h>
#include <iostream>
#include <cmath>
#include <geometry_msgs/PoseStamped.h>
#include "sensor_msgs/Range.h"
#include "sensor_msgs/LaserScan.h"
#include <pcl/filters/voxel_grid.h>
#include <pcl_conversions/pcl_conversions.h>
#include <pcl/point_cloud.h>
#include <Eigen/Dense>
#include <pcl/point_types.h>

using namespace std;

class VFH{
        geometry_msgs::Quaternion                       q;
        geometry_msgs::PoseStamped                      need_pose;
        sensor_msgs::LaserScan                          range_msg;
        ros::Subscriber                                 globalPositionSub, rangeSub, needPoseSub;
        ros::Publisher                                  desPosePub;
        ros::NodeHandle                                 n;
        double                                          x, y, z, pitch, roll, yaw, distance_to_obstacle, max_range_view,
                                                        last_direction;
        double                                          need_point_x, need_point_y, histogram[36];
        int                                             occupancy_histogram[36], buffer_occupancy_histogram[36], buffer_occupancy_histogram_2[36];
    public:
        void needPositionCallback(const geometry_msgs::PoseStamped::ConstPtr& msg);
        VFH(ros::NodeHandle n);
        void globalPositionCallback(const geometry_msgs::PoseStamped::ConstPtr& msg);
        void rangeCallback(const sensor_msgs::LaserScan::ConstPtr& msg);
        void rosNodeInit();
        void range_to_map_coordinate();
        void create_histogram();
        int choose_free_direction(int need_direction);
        void send_message(int direction, double distance);
        void choose_direction();

};

