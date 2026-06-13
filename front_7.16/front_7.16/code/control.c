#include "control.h"

//电机控制
void motor_control(MOTOR_TYPE motor,int16 duty)
{
    uint8 dirl = (duty > 0) ? 1:0;  //根据占空比正负赋予电机旋转方向
    uint8 dirr = (duty > 0) ? 0:1;  //根据占空比正负赋予电机旋转方向
    switch(motor)
    {
        case motorA: //左电机
            pwm_set_duty(PWM_L1,abs(duty)); //赋予左电机占空比
            gpio_set_level(DIR_L1,dirl);//赋予左电机旋转方向
            break;
        case motorB: //右电机
            pwm_set_duty(PWM_R1,abs(duty)); //赋予右电机占空比
            gpio_set_level(DIR_R1,dirr);//赋予右电机旋转方向
            break;
    }
}
void Motor_Left(int32 PWM_L)
{
    if(PWM_L >= 0) //电机左   转
    {
        pwm_set_duty(MOTOR_LEFT_A, PWM_L);
        pwm_set_duty(MOTOR_LEFT_B, 0);
    }
    else                //电机左   转
    {
        pwm_set_duty(MOTOR_LEFT_A, 0);
        pwm_set_duty(MOTOR_LEFT_B, -PWM_L);
    }
}
void Motor_Right(int32 PWM_R)
{
    if(PWM_R >= 0) //电机右   转
    {
        pwm_set_duty(MOTOR_RIGHT_A, PWM_R);
        pwm_set_duty(MOTOR_RIGHT_B, 0);
    }
    else                //电机右   转
    {
        pwm_set_duty(MOTOR_RIGHT_A, 0);
        pwm_set_duty(MOTOR_RIGHT_B, -PWM_R);
    }
}
// 计算无刷电调转速   （1ms - 2ms）/20ms * PWM_DUTY_MAX (PWM_DUTY_MAX是PWM的满占空比时候的值,默认值为10000)
// 无刷电调转速 0%   为 500
// 无刷电调转速 20%  为 600
// 无刷电调转速 40%  为 700
// 无刷电调转速 60%  为 800
// 无刷电调转速 80%  为 900
// 无刷电调转速 100% 为 1000
void Brushless_Control(pwm_channel_enum pwmch, uint16 Duty)
{
    pwm_set_duty(pwmch, Duty);
}
