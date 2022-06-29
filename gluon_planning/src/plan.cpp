#include<math.h>
#include<ros/ros.h>
#include<moveit/move_group_interface/move_group_interface.h>
#include<moveit/robot_trajectory/robot_trajectory.h>
#include<geometry_msgs/PoseStamped.h>
geometry_msgs::Pose target_pose;
using namespace std;

void flightGearCallback(const geometry_msgs::PoseStamped::ConstPtr &msg)
{
        target_pose.orientation = msg->pose.orientation;
 
        target_pose.position.x = 0.0617;
        target_pose.position.y = 0.0997;
        target_pose.position.z = 0.3769;
        //ROS_INFO("HEARD:%f,%f,%f,%f",msg->pose.orientation.w,msg->pose.orientation.x,msg->pose.orientation.y,msg->pose.orientation.z);
}

int main(int argc, char **argv)
{
    ros::init(argc,argv,"moveit_circle_demo");


    ros::AsyncSpinner spinner(1);
    spinner.start();

    moveit::planning_interface::MoveGroupInterface arm("arm");
    
    std::string end_effector_link = arm.getEndEffectorLink();
    std::string reference_frame = "base_link";
    arm.setPoseReferenceFrame(reference_frame);


    //当运动规划失败后，允许重新规划
    arm.allowReplanning(true);
    
    //设置位置(单位：米)和姿态（单位：弧度）的允许误差
    arm.setGoalPositionTolerance(0.2);
    arm.setGoalOrientationTolerance(0.01);

    //设置允许的最大速度和加速度
    arm.setMaxAccelerationScalingFactor(1);
    arm.setMaxVelocityScalingFactor(1);
   

    
    // 控制机械臂先回到初始化位置
    arm.setNamedTarget("home");
    arm.move();

    target_pose.position.x = 0.0617;
    target_pose.position.y = 0.0997;
    target_pose.position.z = 0.3769;
    sleep(1);

    ros::NodeHandle n;
    ros::Subscriber sub = n.subscribe("flightgear_interface/pose",1000,flightGearCallback);
    while(1)
    {
        arm.setApproximateJointValueTarget(target_pose);
        moveit::planning_interface::MoveGroupInterface::Plan plan;
        arm.plan(plan);
        int len = plan.trajectory_.joint_trajectory.points.size();

        double end_positions[5] = {
            plan.trajectory_.joint_trajectory.points[len -1].positions[0],
            plan.trajectory_.joint_trajectory.points[len -1].positions[1],
            plan.trajectory_.joint_trajectory.points[len -1].positions[2],
            plan.trajectory_.joint_trajectory.points[len -1].positions[3],
            plan.trajectory_.joint_trajectory.points[len -1].positions[4],
        };
        std::cout << end_positions[2] << ", " << end_positions[3]<< ", " << end_positions[4] << endl;
        // arm.setApproximateJointValueTarget(target_pose); //use approximate IK solution
        // //arm.setPoseTarget(target_pose);
        
        // moveit::planning_interface::MoveItErrorCode result = arm.asyncMove();
        // if (bool(result) == true)
        // {
        //     ROS_INFO("Move to target");
        // }
        // else
        // {
        //     ROS_ERROR("Move to target failed (error %d)", result.val);
        // }
        sleep(3.0);
        ROS_INFO("FINISH:%f,%f,%f,%f",target_pose.orientation.w,target_pose.orientation.x,target_pose.orientation.y,target_pose.orientation.z);
    
    }

    return 0;

}    
