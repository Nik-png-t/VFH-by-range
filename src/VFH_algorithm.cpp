#include <header/VFH_algorithm.hpp>

// шум побеждает нас
// облет препятствий очень плохой или никакой


int change_len(double value, double max){
    if (value >= max){return value - max;}
    if (value < 0){return value + max;}
    return value;
}

int is_wrong_range(int * massive, int point, int range){
    for (int i = range; i >-range-1; i--){
        if (massive[point+i]){return 0;}
    }
    return 1;
}

VFH::VFH(ros::NodeHandle node): n(node){
    /*
    rostopic pub vehicle/desPose geometry_msgs/PoseStamped "header:
  seq: 0
  stamp:
    secs: 0
    nsecs: 0
  frame_id: ''
pose:
  position:
    x: 1.0
    y: 1.0
    z: 5.0
  orientation:
    x: 0.0
    y: 0.0
    z: 0.0
    w: 0.0"
    rostopic pub need_position/pose geometry_msgs/PoseStamped "header:
  seq: 0
  stamp:
    secs: 0
    nsecs: 0
  frame_id: ''
pose:
  position:
    x: 0.0
    y: 0.0
    z: 5.0
  orientation:
    x: 0.0
    y: 0.0
    z: 0.0
    w: 0.0"
    */
    distance_to_obstacle = 4;
    max_range_view = 10;
    need_point_x = 10;
    need_point_y = 0;

    last_direction = 0;
    rosNodeInit();
}

void VFH::rosNodeInit(){
    rangeSub = n.subscribe<sensor_msgs::LaserScan>("/laser/scan", 100, &VFH::rangeCallback, this);
    globalPositionSub = n.subscribe<geometry_msgs::PoseStamped>("/mavros/local_position/pose", 100, &VFH::globalPositionCallback, this);
    desPosePub = n.advertise<geometry_msgs::PoseStamped>("vehicle/desPose", 10);
    needPoseSub = n.subscribe<geometry_msgs::PoseStamped>("need_position/pose", 10 ,&VFH::needPositionCallback, this);
}

void VFH::needPositionCallback(const geometry_msgs::PoseStamped::ConstPtr& msg){
    need_point_x = msg->pose.position.x;
    need_point_y = msg->pose.position.y;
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
            if (range_msg.ranges[change_len(i*10+j+yaw*180/M_PI+180, 360)] != numeric_limits<sensor_msgs::Range::_range_type>::infinity()){
                histogram[i] += range_msg.ranges[change_len(i*10+j+yaw*180/M_PI+180, 360)];}
            else{
                histogram[i]+= max_range_view;
            }
        }
    }
}

void VFH::create_histogram(){
    for (int i = 0; i < 36; i++){
        buffer_occupancy_histogram_2[i] = buffer_occupancy_histogram[i];
        buffer_occupancy_histogram[i] = occupancy_histogram[i];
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
    int direction = need_direction;
    int direction_1 = direction, direction_2 = direction;
    for (int i = direction_1; direction_1<36; i++){
        direction = direction_1;
        if (is_wrong_range(occupancy_histogram, direction, 2)  or is_wrong_range(buffer_occupancy_histogram, direction, 2) or is_wrong_range(buffer_occupancy_histogram_2, direction, 2)){
                return direction;
                }
        direction_1 += 1;
    }
    for (int i = direction_2; 0<=direction_2; i++){
        direction = direction_2;
        if (is_wrong_range(occupancy_histogram, direction, 2)  or is_wrong_range(buffer_occupancy_histogram, direction, 2) or is_wrong_range(buffer_occupancy_histogram_2, direction, 2)){
                return direction;
                }
        direction_2 -= 1;
    }
    return -1;
}

void VFH::send_message(int direction, double distance){
    // fly near 0.2 meters
    if (direction != -1){
    need_pose.pose.position.x = x + (distance<2?distance:2)*cos((direction)*10/180.0*M_PI);
    need_pose.pose.position.y = y + (distance<2?distance:2)*sin((direction)*10/180.0*M_PI);
    need_pose.pose.position.z = 3;
    cout << need_pose.pose.position.x << " " << need_pose.pose.position.y << endl;

    desPosePub.publish(need_pose);}
}

void VFH::choose_direction(){
    // choose direction and send message to autopilot or auto script COM_RCL_EXCEPT
    double x_ = need_point_x-x ;
    double y_ = need_point_y-y ;
    double r = sqrt(pow(x_, 2) + pow(y_, 2));
    if (r !=0){
        double angle = atan(y_/x_)*180/M_PI;
        if (y_<0){angle+=180;}
        if (y_<=0 and x_>0){angle+=180;}
        if (y_>=0 and x_<0){angle+=180;}
        int need_direction = (angle/10+last_direction)/2;
        
        //cout << angle << " " << need_direction << endl;
        send_message(choose_free_direction(need_direction), r);
        last_direction = angle/10;
    }
    else{cout << "We are near Point" << endl;}
}
