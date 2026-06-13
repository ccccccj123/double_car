#ifndef CODE_SYSTEM_H_
#define CODE_SYSTEM_H_
#include "zf_common_headfile.h"

#define MOTORA_PWM_PIN ATOM0_CH1_P21_3      //左电机pwm引脚
#define MOTORA_DIR_PIN P21_2               //左电机方向引脚
#define MOTORB_PWM_PIN ATOM0_CH3_P21_5    //右电机pwm引脚
#define MOTORB_DIR_PIN P21_4             //右电机方向引脚
#define MOTOR_LEFT_A    (ATOM0_CH4_P02_4)
#define MOTOR_LEFT_B    (ATOM0_CH5_P02_5)
#define MOTOR_RIGHT_A   (ATOM0_CH6_P02_6)
#define MOTOR_RIGHT_B   (ATOM0_CH7_P02_7)

#define SEVER_PWM_PIN ATOM1_CH1_P33_9   //舵机pwm引脚
#define BUZZER_PIN     P33_10          //蜂鸣器引脚
#define KEY1    P20_8                  //按键1  ↑
#define KEY2    P20_7                //按键2   ↓
#define KEY3    P20_6               //按键3    →
#define KEY4    P20_9              //按键4     ←
#define KEY5    P20_10            //按键5       中
#define KEY6    P33_8
#define SWITCH1  P13_1          //拨码开关
#define SWITCH2  P13_2         //拨码开关

#define ENCODER_L       (TIM2_ENCODER)
#define ENCODER_L_A     (TIM2_ENCODER_CH1_P33_7)
#define ENCODER_L_B     (TIM2_ENCODER_CH2_P33_6)

#define ENCODER_R       (TIM6_ENCODER)
#define ENCODER_R_A     (TIM6_ENCODER_CH1_P20_3)
#define ENCODER_R_B     (TIM6_ENCODER_CH2_P20_0)
#define SERVO_MOTOR_PWM             (ATOM1_CH1_P33_9)

#define DIR_R1              (P21_4)
#define PWM_R1              (ATOM1_CH3_P21_5)
#define DIR_L1              (P21_3)
#define PWM_L1              (ATOM0_CH0_P21_2)

#define Bruless_L              (ATOM0_CH4_P02_4)
#define Bruless_R              (ATOM0_CH6_P02_6)

void all_init(void);                   //总初始化函数
void motor_init(void);                //电机初始化函数
void sever_init(void);               //舵机初始化函数
void encoder_init(void);            //编码器初始化函数
void time_init(void);              //定时器初始化函数
void buzzer_init(void);           //蜂鸣器初始化函数
void button_init(void);          //按键初始化函数
void Brushless_Init(void);      //无刷初始化
#endif /* CODE_SYSTEM_H_ */
