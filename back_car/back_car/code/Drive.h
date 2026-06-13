/*
 * Drive.h
 *
 *  Created on: 2025年1月15日
 *      Author: Linzekai
 */

#ifndef CODE_DRIVE_H_
#define CODE_DRIVE_H_
#include "zf_common_headfile.h"


//1. 结构体类型定义
// struct KFPTypeS
//{
//    float P; //估算协方差
//    float G; //卡尔曼增益
//    float Q; //过程噪声协方差,Q增大，动态响应变快，收敛稳定性变坏
//    float R; //测量噪声协方差,R增大，动态响应变慢，收敛稳定性变好
//    float Output; //卡尔曼滤波器输出
//}; //Kalman Filter parameter type Struct
//typedef struct KFPTypeS KFPTypeS_Struct;
//typedef KFPTypeS_Struct *KFPType_Struct;

extern int32 sum1,sum2,sum3;
int16 KalmanFilter(float input);
int16 KalmanFilter2(float input2);

void Motor_Drive(void);


typedef struct
{
        float target;
        float ek;
        float ek1;
        float ek2;
        float kp,ki,kd;
        float integral;
        float output;
        float inner_output;
}PID;

typedef struct
{
        PID pid_yaw_speed;
        PID pid_turn;
        PID pid_speedl;
        PID pid_speedr;
        PID pid_distance;

}PIDinit;

extern PIDinit pid_init;
#define MAX_DUTY            (10 )                                               // 最大 MAX_DUTY% 占空比
#define DIR_R1              (P02_4)
#define PWM_R1              (ATOM0_CH5_P02_5)
#define DIR_L1              (P02_6)
#define PWM_L1              (ATOM0_CH7_P02_7)
void PID_init(void);
void Motor(void);
int16 KalmanFilter(float input);
int16 KalmanFilter2(float input2);
float PID_Speedr(float nowdata, float target);
float PID_Speedl(float nowdata, float target);
extern int16 KAL_templ_pluse;
extern int16 KAL_tempr_pluse;
extern int32 pwmout_R,pwmout_L;
extern int D_dian;
extern float P_dian,I_dian;
extern uint8 P_distance,D_distance;
extern uint16 Set_Speed;
extern int set_speedr,set_speedl;
extern bool Start_Flag;
extern int8 Multiple[19][19];
extern int stop_flag,start_flag;
#endif /* CODE_DRIVE_H_ */
