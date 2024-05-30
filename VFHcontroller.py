# -*- coding: utf-8 -*-
import rospy
import math
from sensor_msgs.msg import LaserScan
from geometry_msgs.msg import PoseStamped, Point


class VFH:
    def __init__(self):

        self.max_range_of_view = 10
        self.histogram_size = 12
        self.part_histogram_size = 360//self.histogram_size
        self.max_speed = 10
        self.direction = None
        self.global_pose = None
        self.histogram = None
        self.need_position = Point(100, 100, 4)

        rospy.Subscriber('/laser/scan', LaserScan, self.laser_scan_callback)
        rospy.Subscriber("/mavros/local_position/pose", PoseStamped, self.global_pose_callback)
        self.need_pose_pub = rospy.Publisher("vehicle/desPose", PoseStamped, queue_size=10)
    
    def global_pose_callback(self, msg):
        self.global_pose = msg.pose

    def laser_scan_callback(self, msg):
        # create a map from the laser points size = self.histogram_size
        _map = [list(sorted([msg.ranges[i+j*self.part_histogram_size] for i in range(self.part_histogram_size)])) for j in range(self.histogram_size)]
        
        # remove infinity at map
        for part_map in _map:
            for a, point in enumerate(part_map):
                if point == float("inf"):
                    part_map[a] = 10

        # create average histogram for each part of the map
        self.histogram = list(map(lambda x: x > self.max_range_of_view/2, [sum(i[:self.part_histogram_size//3])/(self.part_histogram_size//3) for i in _map]))
        # rotate the histogram by the sensor coordinates to the quadrocopter coordinates
        self.histogram = self.histogram[self.histogram_size//2:] + self.histogram[:self.histogram_size//2]
        print(self.histogram)
        # choose direction to send this direction
        self.choose_direction()

    def choose_free_direction(self, need_direction):
        for i in range(self.histogram_size//2):
            directions = [need_direction + i, need_direction - i - 1]
            if directions[0] >= self.histogram_size:
                directions[0] -= self.histogram_size
            if directions[1] < 0:
                directions[1] += self.histogram_size
            for d in directions:
                if self.histogram[d]:
                    if self.direction is not None and self.direction-1 <= d <= self.direction + 1:
                        return self.direction
                    else:
                        return d

        return None
            

    def choose_direction(self):
        """choose direction between need position and global position and calculate free need direction"""
        # calculate the distance between the need position and the our position
        x = self.need_position.x-self.global_pose.position.x
        y = self.need_position.y-self.global_pose.position.y
        z = self.need_position.z-self.global_pose.position.z
        r = math.sqrt(pow(x, 2) + pow(y, 2) + pow(z, 2))
        if (r > 0.5):
            # calculate the angle between the need position and 0 our quadrocopter
            angle = math.atan(y/x)*180/math.pi
            if (y<0):angle+=180
            if (y<=0 and x>0):angle+=180
            if (y>=0 and x<0):angle+=180
            # calculate the need direction of size histogram
            need_direction = int(angle/(self.part_histogram_size))
            # choose and set the free direction near need direction
            self.direction = self.choose_free_direction(need_direction)
            if self.direction is not None:
                self.send_message(r)
            else:
                print("Not free direction selected!")
        else:
            print("We are near point!")
    
    def send_message(self, r):
        need_pose = PoseStamped()
        if r < self.max_speed:
            speed = r
        else:
            speed = self.max_speed
        need_pose.pose.position.x = self.global_pose.position.x + speed*math.cos((self.direction+0.5)*self.part_histogram_size/180.0*math.pi)
        need_pose.pose.position.y = self.global_pose.position.y + speed*math.sin((self.direction+0.5)*self.part_histogram_size/180.0*math.pi)
        need_pose.pose.position.z = self.need_position.z

        self.need_pose_pub.publish(need_pose)

    





if __name__ == "__main__":
    # Инициализируем ноду
    rospy.init_node('simple_mapping')
    # Создаем класс построения карты
    vfh_algorithm = VFH()
    # Запускаем поток обновления событий ros.
    rospy.spin()
