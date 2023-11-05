#include <VFH_algorithm.hpp>

int main(int argc, char **argv){
    ros::init(argc, argv, "VFH_algorithm");
	ros::NodeHandle n;
    ros::Rate rate(60);

    VFH vfh(n);
    while (ros::ok()){
        ros::spinOnce();
        rate.sleep();
    }
    
    return 0;
}
