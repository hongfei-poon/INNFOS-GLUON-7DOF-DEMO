#!/usr/bin/env python
#coding=utf-8
import rospy
import math
from std_msgs.msg import String
from sensor_msgs.msg import JointState
from moveit_msgs.msg import ExecuteTrajectoryActionGoal
import socket               # 导入 socket 模块
import time

s = socket.socket()         # 创建 socket 对象
host = '192.168.149.1' # 获取本地主机名
port = 8908                # 设置端口号
 



def planner_callback(data):
    
    rx=data.goal.trajectory.joint_trajectory.points[-1].positions
  
    position=[0,0,0,0,0]
    position[0]=rx[0]*180/math.pi
    position[1]=rx[1]*180/math.pi
    position[2]=-rx[2]*180/math.pi
    position[3]=rx[3]*180/math.pi
    position[4]=rx[4]*180/math.pi

    position[2]=position[2]+90
 
    print(position)
    
    
    
    for i in range(5):
        
        position[i]=position[i]*4+500
        tx='_EOC_'+str(6-i)+','+str(int(round(position[i])))+','+str(1000)
        s.send(tx)
        time.sleep(0.05)
    tx='_EOC_'+str(1)+','+str(300)+','+str(1000)
    s.send(tx)
def listener():

    # In ROS, nodes are uniquely named. If two nodes with the same
    # node are launched, the previous one is kicked off. The
    # anonymous=True flag means that rospy will choose a unique
    # name for our 'listener' node so that multiple listeners can
    # run simultaneously.
    rospy.init_node('comm', anonymous=True) #设置名字为listener的节点,加入随机数

    rospy.Subscriber("/execute_trajectory/goal", ExecuteTrajectoryActionGoal, planner_callback) #订阅名字为 chatter的话题

    # spin() simply keeps python from exiting until this node is stopped
    rospy.spin()

if __name__ == '__main__':
    try:
        s.connect((host, port))
        print('connect success')
        listener()
    
    except:
        print('failed')
        s.close()
