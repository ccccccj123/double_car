#include "imu660.h"

imudata imu660ra;

void Getimu660(void)
{
    imu660ra_get_acc();//获取加速度计数据
    imu660ra_get_gyro();//获取陀螺仪数据
    imu660ra.ax = imu660ra_gyro_transition(imu660ra_acc_x);
    imu660ra.ay = imu660ra_gyro_transition(imu660ra_acc_y);
    imu660ra.az = imu660ra_gyro_transition(imu660ra_acc_z);
    imu660ra.gx = (int)imu660ra_gyro_transition(imu660ra_gyro_x);
    imu660ra.gy = (int)imu660ra_gyro_transition(imu660ra_gyro_y);
    imu660ra.gz = (int)imu660ra_gyro_transition(imu660ra_gyro_z);
//    if(abs(imu660ra.gz)<10)
//    {
//        imu660ra.gz = 0;
//    }
    sumz+=(imu660ra.gz)/5;
}

