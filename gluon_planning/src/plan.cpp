#include<math.h>
#include<ros/ros.h>
#include<moveit/move_group_interface/move_group_interface.h>
#include<moveit/robot_trajectory/robot_trajectory.h>
#include<geometry_msgs/PoseStamped.h>


void flightGearCallback(const geometry_msgs::PoseStamped::ConstPtr &msg)
{
    ROS_INFO("HEARD");
}

int main(int argc, char **argv)
{
    ros::init(argc,argv,"moveit_circle_demo");
    ros::NodeHandle n;
    ros::Subscriber sub = n.subscribe("flightgear_interface/pose",1000,flightGearCallback);

    ros::AsyncSpinner spinner(1);
    spinner.start();

    moveit::planning_interface::MoveGroupInterface arm("arm");
    std::string end_effector_link = arm.getEndEffectorLink();
    std::string reference_frame = "base_link";
    arm.setPoseReferenceFrame(reference_frame);


    //当运动规划失败后，允许重新规划
    arm.allowReplanning(true);

    //设置位置(单位：米)和姿态（单位：弧度）的允许误差
    arm.setGoalPositionTolerance(0.001);
    arm.setGoalOrientationTolerance(0.01);

    //设置允许的最大速度和加速度
    arm.setMaxAccelerationScalingFactor(0.8);
    arm.setMaxVelocityScalingFactor(0.8);

    // 控制机械臂先回到初始化位置
    arm.setNamedTarget("home");
    arm.move();
    sleep(1);

    while(1)
    {


        // pos1
        geometry_msgs::Pose target_pose;//
        target_pose.orientation.x = 0.9549;
        target_pose.orientation.y = -1.1084;
        target_pose.orientation.z = 8.4388;
        target_pose.orientation.w = 0.2967;
        target_pose.position.x = 0.0617;
        target_pose.position.y = 0.0997;
        target_pose.position.z = 0.3769;
        arm.setApproximateJointValueTarget(target_pose); //use approximate IK solution
        //arm.setPoseTarget(target_pose);
        arm.move();

        // pos2
     
        target_pose.orientation.x = -0.39596;
        target_pose.orientation.y = -0.024754;
        target_pose.orientation.z = 0.062624;
        target_pose.orientation.w = 0.9157;
        target_pose.position.x = 0.06083;
        target_pose.position.y = 0.11798;
        target_pose.position.z = 0.38091;
        arm.setApproximateJointValueTarget(target_pose); //use approximate IK solution
        //arm.setPoseTarget(target_pose);
        arm.move();
    }

    return 0;

}    
