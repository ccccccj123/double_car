/*
 * button.c
 *
 *  Created on: 2025年3月13日
 *      Author: Linzekai
 */
#include "zf_common_headfile.h"
uint8 Clear_Flag=0;
uint8 Last_Clear=0;

int8 Arrow_Num=0;
int8 Last_Arrow_Num=0;
void Button(void)
{
    if(gpio_get_level(SWITCH2))             //2拨下
    {
        if((Last_Clear-Clear_Flag)!=0 || (Last_Arrow_Num-Arrow_Num)!=0)
        {
            ips200_clear();
        }
        if(gpio_get_level(SWITCH1))         //1拨下
        {
            IPS_show();
            Last_Clear=Clear_Flag;
            Clear_Flag=1;
        }
        else                                //1拨上
        {
            Last_Arrow_Num=Arrow_Num;
            if(!gpio_get_level(KEY1))
            {
                system_delay_ms(200);
                Arrow_Num--;
                if(Arrow_Num<0)
                {
                    Arrow_Num=12;            //改这
                }
            }
            else if(!gpio_get_level(KEY2))
            {
                system_delay_ms(200);
                Arrow_Num++;
                if(Arrow_Num>12)             //改这
                {
                    Arrow_Num=0;
                }
            }

            ips200_show_string(0,Arrow_Num*16,"->");
            Last_Clear=Clear_Flag;
            Clear_Flag=2;

            switch (Arrow_Num)
            {
                case 0:
                    if(!gpio_get_level(KEY3))
                    {
                        system_delay_ms(200);
                        ave_speed+=5;
                    }
                    else if(!gpio_get_level(KEY4))
                    {
                        system_delay_ms(200);
                        ave_speed-=5;
                    }
                    break;
                case 1:
                    if(!gpio_get_level(KEY3))
                    {
                        system_delay_ms(200);
                        pid_init.pid_turn.kp+=0.3;
                    }
                    else if(!gpio_get_level(KEY4))
                    {
                        system_delay_ms(200);
                        pid_init.pid_turn.kp-=0.3;
                    }
                    break;
                case 2:
                    if(!gpio_get_level(KEY3))
                    {
                        system_delay_ms(200);
                        pid_init.pid_turn.kd+=2;
                    }
                    else if(!gpio_get_level(KEY4))
                    {
                        system_delay_ms(200);
                        pid_init.pid_turn.kd-=2;
                    }
                    break;
                case 3:
                    if(!gpio_get_level(KEY3))
                    {
                        system_delay_ms(200);
                        pid_init.pid_yaw_speed.kp+=0.05;
                    }
                    else if(!gpio_get_level(KEY4))
                    {
                        system_delay_ms(200);
                        pid_init.pid_yaw_speed.kp-=0.05;
                    }
                    break;
                case 4:
                    if(!gpio_get_level(KEY3))
                    {
                        system_delay_ms(200);
                        pid_init.pid_yaw_speed.kd+=0.07;
                    }
                    else if(!gpio_get_level(KEY4))
                    {
                        system_delay_ms(200);
                        pid_init.pid_yaw_speed.kd-=0.07;
                    }
                    break;
                case 5:
                    if(!gpio_get_level(KEY3))
                    {
                        system_delay_ms(200);
                        pid_init.pid_speedl.kp+=0.2;
                    }
                    else if(!gpio_get_level(KEY4))
                    {
                        system_delay_ms(200);
                        pid_init.pid_speedl.kp-=0.2;
                    }
                    break;
                case 6:
                    if(!gpio_get_level(KEY3))
                    {
                        system_delay_ms(200);
                        pid_init.pid_speedl.ki+=0.02;
                    }
                    else if(!gpio_get_level(KEY4))
                    {
                        system_delay_ms(200);
                        pid_init.pid_speedl.ki-=0.02;
                    }
                    break;
                case 7:
                    if(!gpio_get_level(KEY3))
                    {
                        system_delay_ms(200);
                        pid_init.pid_speedr.kp+=0.2;
                    }
                    else if(!gpio_get_level(KEY4))
                    {
                        system_delay_ms(200);
                        pid_init.pid_speedr.kp-=0.2;
                    }
                    break;
                case 8:
                    if(!gpio_get_level(KEY3))
                    {
                        system_delay_ms(200);
                        pid_init.pid_speedr.ki+=0.02;
                    }
                    else if(!gpio_get_level(KEY4))
                    {
                        system_delay_ms(200);
                        pid_init.pid_speedr.ki-=0.02;
                    }
                    break;
                case 9:
                    if(!gpio_get_level(KEY3))
                    {
                        system_delay_ms(200);
                        xline+=1;
                    }
                    else if(!gpio_get_level(KEY4))
                    {
                        system_delay_ms(200);
                        xline-=1;
                    }
                    break;
                case 10:
                    if(!gpio_get_level(KEY3))
                    {
                        system_delay_ms(200);
                        dajin_a+=4;
                    }
                    else if(!gpio_get_level(KEY4))
                    {
                        system_delay_ms(200);
                        dajin_a-=4;
                    }
                    break;
                case 11:
                    if(!gpio_get_level(KEY3))
                    {
                        system_delay_ms(200);
                        fuya_max+=100;
                    }
                    else if(!gpio_get_level(KEY4))
                    {
                        system_delay_ms(200);
                        fuya_max-=100;
                    }
                    break;
                case 12:
                    if(!gpio_get_level(KEY3))
                    {
                        system_delay_ms(200);
                        jiasu_xishu+=2;
                    }
                    else if(!gpio_get_level(KEY4))
                    {
                        system_delay_ms(200);
                        jiasu_xishu-=2;
                    }
                    break;
//                case 4:
//                    if(!gpio_get_level(KEY_3))
//                    {
//                        system_delay_ms(200);
//                        P_dian+=1;
//                    }
//                    else if(!gpio_get_level(KEY_4))
//                    {
//                        system_delay_ms(200);
//                        P_dian-=1;
//                    }
//                    break;
//                case 5:
//                    if(!gpio_get_level(KEY_3))
//                    {
//                        system_delay_ms(200);
//                        I_dian+=0.02;
//                    }
//                    else if(!gpio_get_level(KEY_4))
//                    {
//                        system_delay_ms(200);
//                        I_dian-=0.02;
//                    }
//                    break;
//                case 6:
//                    if(!gpio_get_level(KEY_3))
//                    {
//                        system_delay_ms(200);
//                        D_dian+=1;
//                    }
//                    else if(!gpio_get_level(KEY_4))
//                    {
//                        system_delay_ms(200);
//                        D_dian-=1;
//                    }
//                    break;
//                case 7:
//                    if(!gpio_get_level(KEY_3))
//                    {
//                        system_delay_ms(200);
//                        Set_Speed+=5;
//                    }
//                    else if(!gpio_get_level(KEY_4))
//                    {
//                        system_delay_ms(200);
//                        Set_Speed-=5;
//                    }
//                    break;
//                case 8:
//                    if(!gpio_get_level(KEY_3))
//                    {
//                        system_delay_ms(200);
//                        Threshold+=5;
//                    }
//                    else if(!gpio_get_level(KEY_4))
//                    {
//                        system_delay_ms(200);
//                        Threshold-=5;
//                    }
//                    break;
//                default:
//                    break;
//
            }
            IPS_show2();
        }
        if(!gpio_get_level(KEY6))
        {
            system_delay_ms(200);
            Start_Drive++;
            if(Start_Drive>2)
            {
                Start_Drive=0;
            }
        }
    }

}
