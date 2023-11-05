#include <header/VFH_algorithm.hpp>

int change_len(double value, double max){
    if (value >= max){return value - max;}
    if (value < 0){return value + max;}
    return value;
}

VFH::VFH(ros::NodeHandle node): n(node){
    distance_to_obstacle = 7;
    max_range_view = 10;
    need_point_x = 0;
    need_point_y = 20;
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

int VFH::choose_free_direction(int need_direction){
    //choose free direction
    int direction_1 = need_direction;
    int direction_2 = need_direction;
    while (1){

        if (direction_1 == -1){}
        else if (occupancy_histogram[direction_1]==0){
            direction_1 -= 1;
        }
        else {return direction_1;}

        if (direction_2 == 36){}
        else if (occupancy_histogram[direction_2]==0){
            direction_2 += 1;
        }
        else {return direction_2;}

        if (direction_1 == -1 and direction_2 == 36){
            cout << "Not find free direction!" << endl;
        }
    }
}

void VFH::send_message(int direction){
    // fly near 0.2 meters
    need_pose.pose.position.x += 0.2*cos(direction*10);
    need_pose.pose.position.y += 0.2*sin(direction*10);
    need_pose.pose.position.z = 3;

    desPosePub.publish(need_pose);
}

void VFH::choose_direction(){
    // choose direction and send message to autopilot or auto script
    double x_ = need_point_x - x;
    double y_ = need_point_y - y;
    double r = sqrt(pow(x_, 2) + pow(y_, 2));
    if (r !=0){
        double cos_ = x_/r;
        int need_direction = (asin(cos_)*180/M_PI)/10;
        send_message(choose_free_direction(need_direction));
    }
    else{cout << "We are near Point" << endl;}
}
