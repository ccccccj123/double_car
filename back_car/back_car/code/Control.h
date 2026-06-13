/*
 * Control.h
 *
 *  Created on: 2025年1月13日
 *      Author: Linzekai
 */

#ifndef CODE_CONTROL_H_
#define CODE_CONTROL_H_
#include "zf_common_headfile.h"
#define SERVO_MOTOR_DUTY(x)         ((float)PWM_DUTY_MAX/(1000.0/(float)SERVO_MOTOR_FREQ)*(0.5+(float)(x)/90.0))                                                                         // 单排排针 SPI 两寸屏 这里宏定义填写 IPS200_TYPE_SPI
#define SERVO_MOTOR_PWM             (ATOM1_CH1_P33_9)                           // 定义主板上舵机对应引脚
#define SERVO_MOTOR_FREQ            (50 )                                       // 定义主板上舵机频率  请务必注意范围 50-300

#define SERVO_MOTOR_L_MAX           (50 )                                       // 定义主板上舵机活动范围 角度
#define SERVO_MOTOR_R_MAX           (150)                                       // 定义主板上舵机活动范围 角度

extern float duty_duo;
extern float P_duo,P2_duo,D_duo,D2_duo;
void Control(void);
extern int error_duo,lasterror_duo;

#endif /* CODE_CONTROL_H_ */
