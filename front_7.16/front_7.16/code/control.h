#ifndef CODE_CONTROL_H_
#define CODE_CONTROL_H_
#include "zf_common_headfile.h"

typedef enum
{
    motorA,//A电机
    motorB,//B电机
} MOTOR_TYPE;// 电机结构体


void motor_control(MOTOR_TYPE motor,int16 duty);    //电机控制函数
void Motor_Left(int32 PWM_L);
void Motor_Right(int32 PWM_R);void Brushless_Control(pwm_channel_enum pwmch, uint16 Duty);
extern int16 duty;

#endif /* CODE_CONTROL_H_ */
