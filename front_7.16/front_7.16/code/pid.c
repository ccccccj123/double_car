#include "pid.h"
PIDinit pid_init;

/**
 * @brief PID参数初始化
 * 可以把每个PID的参数都放在这里
 **/
void PID_init(void)//初始化所有参数
{
    //yaw轴角速度 位置式
    pid_init.pid_yaw_speed.target   = 0;
    pid_init.pid_yaw_speed.ek       = 0;
    pid_init.pid_yaw_speed.ek1      = 0;
    pid_init.pid_yaw_speed.ek2      = 0;
    pid_init.pid_yaw_speed.kp       = 1.18;//1.17
    pid_init.pid_yaw_speed.ki       = 0;
    pid_init.pid_yaw_speed.kd       = 1.3;
    pid_init.pid_yaw_speed.integral = 0;
    pid_init.pid_yaw_speed.output   = 0;

    //速度环 增量式
    pid_init.pid_speedl.target   = 0;
    pid_init.pid_speedl.ek       = 0;
    pid_init.pid_speedl.ek1      = 0;
    pid_init.pid_speedl.ek2      = 0;
    pid_init.pid_speedl.kp       = 10;
    pid_init.pid_speedl.ki       = 0.8;//0.8
    pid_init.pid_speedl.kd       = 0;
    pid_init.pid_speedl.integral = 0;
    pid_init.pid_speedl.output   = 0;
    pid_init.pid_speedl.inner_output = 0;
    //速度环 增量式
    pid_init.pid_speedr.target   = 0;
    pid_init.pid_speedr.ek       = 0;
    pid_init.pid_speedr.ek1      = 0;
    pid_init.pid_speedr.ek2      = 0;
    pid_init.pid_speedr.kp       = 8.1;//10
    pid_init.pid_speedr.ki       = 0.55;//0.8//1.25
    pid_init.pid_speedr.kd       = 0;
    pid_init.pid_speedr.integral = 0;
    pid_init.pid_speedr.output   = 0;
    pid_init.pid_speedr.inner_output = 0;
    //转向环 位置式
    pid_init.pid_turn.target   = 0;
    pid_init.pid_turn.ek       = 0;
    pid_init.pid_turn.ek1      = 0;
    pid_init.pid_turn.ek2      = 0;
    pid_init.pid_turn.kp       = 25.5;//10.5  //200_17  240_21//300 26.5// new 280 27  //nt 280 17 200 13
    pid_init.pid_turn.kp2      = 0;
    pid_init.pid_turn.ki       = 0;
    pid_init.pid_turn.kd       = 33.4;//2.2//2.7//bad3.2//15//230 12// 300 35//nt 280 20 200 21
    pid_init.pid_turn.kd2      = 0;
    pid_init.pid_turn.integral = 0;
    pid_init.pid_turn.output   = 0;
}

/**
 * @brief 位置式PID
 * nowdata是当前数据，target是目标值
 * 积分项需要限幅，防止过度累加
 * 输出看情况决定要不要限幅
 */
//yaw轴角速度 位置式
float PID_yaw_Speed(float nowdata, float target)//角速度增量式
{
    pid_init.pid_yaw_speed.ek = target - nowdata;
    pid_init.pid_yaw_speed.integral += pid_init.pid_yaw_speed.ek;
    pid_init.pid_yaw_speed.output = pid_init.pid_yaw_speed.kp * pid_init.pid_yaw_speed.ek  +
                                    pid_init.pid_yaw_speed.ki * pid_init.pid_yaw_speed.integral +
                                    pid_init.pid_yaw_speed.kd * (pid_init.pid_yaw_speed.ek - pid_init.pid_yaw_speed.ek1);

    pid_init.pid_yaw_speed.ek1 = pid_init.pid_yaw_speed.ek;

    // 输出限幅
    if (pid_init.pid_yaw_speed.output > ave_speed)//160
        pid_init.pid_yaw_speed.output = ave_speed;
    if (pid_init.pid_yaw_speed.output < -(ave_speed))
        pid_init.pid_yaw_speed.output = -(ave_speed);

    return pid_init.pid_yaw_speed.output;
}

//转向环 位置式
float PID_turn(float error)
{




    pid_init.pid_turn.ek = error;
    pid_init.pid_turn.integral += pid_init.pid_turn.ek;

    if((yuanhuan>1&&yuanhuan<6)||(yuanhuanr>1&&yuanhuanr<6))
    {
    pid_init.pid_turn.output = (pid_init.pid_turn.kp*0.95) * pid_init.pid_turn.ek +
            pid_init.pid_turn.kp2*pid_init.pid_turn.ek*abs(pid_init.pid_turn.ek)+
                               pid_init.pid_turn.ki * pid_init.pid_turn.integral +
                               (pid_init.pid_turn.kd*0.85) * (pid_init.pid_turn.ek - pid_init.pid_turn.ek1)-
                               pid_init.pid_turn.kd2*imu660ra.gz;
    }else{
    pid_init.pid_turn.output = pid_init.pid_turn.kp * pid_init.pid_turn.ek +
            pid_init.pid_turn.kp2*pid_init.pid_turn.ek*abs(pid_init.pid_turn.ek)+
                               pid_init.pid_turn.ki * pid_init.pid_turn.integral +
                               pid_init.pid_turn.kd * (pid_init.pid_turn.ek - pid_init.pid_turn.ek1)-
                               pid_init.pid_turn.kd2*imu660ra.gz;
    }

    pid_init.pid_turn.ek1 = pid_init.pid_turn.ek;

    // 角度环限幅
    if (pid_init.pid_turn.output > 5000)
       pid_init.pid_turn.output = 5000;
  if (pid_init.pid_turn.output < -5000)
       pid_init.pid_turn.output = -5000;

    return pid_init.pid_turn.output;
}
//

/**
 * @brief 增量式PID
 * nowdata是当前数据，target是目标值
 * 积分项一般不需要限幅，只需要对输出限幅
 */
//速度环 增量式
float PID_Speedl(float nowdata, float target)//位置式速度环
{
    pid_init.pid_speedl.ek = target - nowdata;
    pid_init.pid_speedl.inner_output +=  pid_init.pid_speedl.kp * (pid_init.pid_speedl.ek - pid_init.pid_speedl.ek1) +
                                 pid_init.pid_speedl.ki * pid_init.pid_speedl.ek ;

    pid_init.pid_speedl.ek2 = pid_init.pid_speedl.ek1;
    pid_init.pid_speedl.ek1 = pid_init.pid_speedl.ek;

if(start==0){
    if(pid_init.pid_speedl.inner_output>1000){
        pid_init.pid_speedl.inner_output=1000;
    }
        if(pid_init.pid_speedl.inner_output<700){
            pid_init.pid_speedl.inner_output=700;
        }
 //   pid_init.pid_speedl.inner_output=300;
}
if(start==1){
    if(pid_init.pid_speedl.inner_output>1700){
        pid_init.pid_speedl.inner_output=1700;
    }
        if(pid_init.pid_speedl.inner_output<1100){
            pid_init.pid_speedl.inner_output=1100;
        }
//    if(pid_init.pid_speedl.inner_output<600){
//        pid_init.pid_speedl.inner_output=600;
//    }
}
if(start==2){
    if(pid_init.pid_speedl.inner_output>5000){
        pid_init.pid_speedl.inner_output=5000;
    }
        if(pid_init.pid_speedl.inner_output<500){
            pid_init.pid_speedl.inner_output=500;
        }
}


    if(pid_init.pid_speedl.inner_output >0)
        pid_init.pid_speedl.output=((pid_init.pid_speedl.inner_output*3.5*0.4)+800);
    else  pid_init.pid_speedl.output=(pid_init.pid_speedl.inner_output*3.5*0.4-600);

    // 限幅
    if (pid_init.pid_speedl.output > 9999)
        pid_init.pid_speedl.output = 9999;
    if (pid_init.pid_speedl.output < -9999)
        pid_init.pid_speedl.output = -9999;
    return pid_init.pid_speedl.output;
}

float PID_Speedr(float nowdata, float target)//位置式速度环
{
    pid_init.pid_speedr.ek = target - nowdata;
    pid_init.pid_speedr.inner_output +=  pid_init.pid_speedr.kp * (pid_init.pid_speedr.ek - pid_init.pid_speedr.ek1) +
                                 pid_init.pid_speedr.ki * pid_init.pid_speedr.ek ;

    pid_init.pid_speedr.ek2 = pid_init.pid_speedr.ek1;
    pid_init.pid_speedr.ek1 = pid_init.pid_speedr.ek;

    if(start==0){
        if(pid_init.pid_speedr.inner_output>1000){
            pid_init.pid_speedr.inner_output=1000;
        }
            if(pid_init.pid_speedr.inner_output<700){
                pid_init.pid_speedr.inner_output=700;
            }
 //       pid_init.pid_speedr.inner_output=300;
    }
    if(start==1){
        if(pid_init.pid_speedr.inner_output>1700){
            pid_init.pid_speedr.inner_output=1700;
        }
            if(pid_init.pid_speedr.inner_output<1100){
                pid_init.pid_speedr.inner_output=1100;
            }
//        if(pid_init.pid_speedr.inner_output<600){
//            pid_init.pid_speedr.inner_output=600;
//        }
    }
    if(start==2){
        if(pid_init.pid_speedr.inner_output>5000){
            pid_init.pid_speedr.inner_output=5000;
        }
            if(pid_init.pid_speedr.inner_output<500){
                pid_init.pid_speedr.inner_output=500;
            }
    }


    if(pid_init.pid_speedr.output >0)
        pid_init.pid_speedr.output=((pid_init.pid_speedr.inner_output*3.5*0.4)+800);
    else  pid_init.pid_speedr.output=(pid_init.pid_speedr.inner_output*3.5*0.4-600);

    // 限幅
    if (pid_init.pid_speedr.output > 9999)
        pid_init.pid_speedr.output = 9999;
    if (pid_init.pid_speedr.output < -9999)
        pid_init.pid_speedr.output = -9999;
    return pid_init.pid_speedr.output;
}






