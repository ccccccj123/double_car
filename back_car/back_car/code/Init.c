/*
 * Init.c
 *
 *  Created on: 2025年1月16日
 *      Author: Linzekai
 */
#include "Init.h"
void All_Init(void)
{
//    SPI_WIFI_Init();
    wireless_uart_init();
        while(1)
          {
              if(mt9v03x_init())
                ips200_show_string(0, 80, "mt9v03x reinit.");
              else
                break;
              system_delay_ms(500);// 短延时快速闪灯表示异常
          }
        // 此处编写用户代码 例如外设初始化代码等
       //
//        seekfree_Init();
        //menu_init();
        imu660ra_init();
        encoder_dir_init(ENCODER_2, ENCODER_2_A, ENCODER_2_B);   // 初始化编码器模块与引脚 方向解码编码器模式
        encoder_dir_init(ENCODER_4, ENCODER_4_A, ENCODER_4_B);   // 初始化编码器模块与引脚 方向解码编码器模式
        pwm_init(SERVO_MOTOR_PWM, 300, 890*6);
        pwm_init(ATOM2_CH0_P33_10,1500,0);
        PID_init();
        gpio_init(DIR_R1, GPO, GPIO_HIGH, GPO_PUSH_PULL);        // GPIO 初始化为输出 默认上拉输出高
        pwm_init(PWM_R1, 17000, 0);                              // PWM 通道初始化频率 17KHz 占空比初始为 0
        gpio_init(DIR_L1, GPO, GPIO_HIGH, GPO_PUSH_PULL);        // GPIO 初始化为输出 默认上拉输出高
        pwm_init(PWM_L1, 17000, 0);                              // PWM 通道初始化频率 17KHz 占空比初始为 0
        pit_ms_init(CCU60_CH0, 5);
        pit_ms_init(CCU60_CH1, 5);
        ips200_show_string(0, 16, "init success.");
}


