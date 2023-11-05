#include <header/VFH_algorithm.hpp>

int change_len(double value, double max){
    if (value >= max){return value - max;}
    if (value < 0){return value + max;}
    return value;
}

VFH::VFH(ros::NodeHandle node): n(node){
    distance_to_obstacle = 7;
    max_range_view = 10;
    need_point(0, 20);
    rosNodeInit();
}

void VFH::rosNodeInit(){
    rangeSub = n.subscribe<sensor_msgs::LaserScan>("/laser/scan", 100, &VFH::rangeCallback, this);
    globalPositionSub = n.subscribe<geometry_msgs::PoseStamped>("/mavros/local_position/pose", 100, &VFH::globalPositionCallback, this);
    desPosePub = n.advertise<geometry_msgs::PoseStamped>("/mavros/setpoint_raw/local", 10);
}

void VFH::globalPositionCallback(const geometry_msgs::PoseStamped::ConstPtr& msg){
    x = msg->pose.position.x;
    y = msg->pose.position.y;
    z = msg->pose.position.z;
    q = msg->pose.orientation;

}

void VFH::rangeCallback(const sensor_msgs::LaserScan::ConstPtr& msg){
    range_msg = *msg;
    range_to_map_coordinate(); // convert from range to map coordinates
    create_histogram(); // create histogram
    choose_direction(); // choose need_pose
    desPosePub.publish(need_pose);
}

void VFH::range_to_map_coordinate(){
    double siny_cosp = 2 * (q.w * q.z + q.x * q.y);
    double cosy_cosp = 1 - 2 * (q.y * q.y + q.z * q.z);
    double yaw = atan2(siny_cosp, cosy_cosp);
    for (int i = 0; i< 36; i++){
        // 36 cell histogram
        histogram[i] = 0;
        for (int j = 0; j < 10 ; j++){
            // 10 gradus = 1 cell
            if (range_msg.ranges[change_len(i*10+j+yaw*180/M_PI, 360)] != numeric_limits<sensor_msgs::Range::_range_type>::infinity()){
                histogram[i] += range_msg.ranges[change_len(i*10+j+yaw*180/M_PI, 360)];}
            else{
                histogram[i]+= max_range_view;
            }
        }
    }
}

void VFH::create_histogram(){
    for (int i = 0; i < 36; i++){
        if (histogram[i]/10 < distance_to_obstacle){
            occupancy_histogram[i] = 1;
        }
        else{
            occupancy_histogram[i] = 0;
            }
    }
}

void VFH::choose_direction(){

}
