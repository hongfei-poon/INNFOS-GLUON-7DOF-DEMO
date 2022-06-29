#!/usr/bin/env python
# coding: UTF-8
from cmath import pi
import rospy
import socket
import math
from geometry_msgs.msg import PoseStamped


if __name__ == '__main__':
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.bind(('', 5500)) 
    

    try:        
        pub = rospy.Publisher('flightgear_interface/pose', PoseStamped, queue_size=10)
        rospy.init_node('talker', anonymous=True)
        rate = rospy.Rate(10) # 10hz
        while not rospy.is_shutdown():
            revcData, (remoteHost, remotePort) = sock.recvfrom(1024)
            print("[%s:%s] connect" % (remoteHost, remotePort))     # 接收客户端的ip, port
            roll_inx = revcData.find('B')
            pitch_inx = revcData.find('P')
            heading_inx = revcData.find('H')
            roll = float(revcData[(roll_inx+2):(roll_inx+2+5)])
            pitch = float(revcData[(pitch_inx+2):(pitch_inx+2+5)])
            yaw = float(revcData[(heading_inx+2):(heading_inx+2+3)])
            print(roll,pitch,yaw)
          
            if(roll>35):
                roll=35
            if(roll<-35):
                roll=-35
            if(pitch>35):
                pitch=35
            if(pitch<-35):
                pitch=-35


            roll=roll*math.pi/180
            pitch=pitch*math.pi/180
            yaw=0
            p=PoseStamped()
            cy = math.cos(yaw * 0.5)
            sy = math.sin(yaw * 0.5)
            cp = math.cos(pitch * 0.5)
            sp = math.sin(pitch * 0.5)
            cr = math.cos(roll * 0.5)
            sr = math.sin(roll * 0.5)
            p.pose.orientation.w = cy * cp * cr + sy * sp * sr
            p.pose.orientation.x = cy * cp * sr - sy * sp * cr
            p.pose.orientation.y = sy * cp * sr + cy * sp * cr
            p.pose.orientation.z = sy * cp * cr - cy * sp * sr
            print(p)

            pub.publish(p)
            rate.sleep()
    except rospy.ROSInterruptException:
        sock.close()
        rospy.loginfo('ROS QUIT')
        quit()
        
    sock.close()


