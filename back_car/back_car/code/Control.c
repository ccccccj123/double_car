/*
 * Control.c
 *
 *  Created on: 2025Äê1ÔÂ13ÈÕ
 *      Author: Linzekai
 */
#include "Control.h"
float limit_duo;
int error_duo=0,lasterror_duo=0;
float duty_duo=0;
float P_duo=2.55f,P2_duo=0.0f,D_duo=18,D2_duo=0; //   P_duo=3.0    D_duo=2.6       P_duo=2.80,   P2_duo=0.1,   D_duo=1.80,    D2_duo=0.20;
// P2.5  D3  230
int limit_flag=0;
void Control(void)
{
    limit_duo=70.0f;
    error_duo=-X_Error;
//    if(abs(error_duo)<=5)
//    {
//        error_duo=0;
//    }
    duty_duo=P_duo*error_duo+abs(error_duo)*error_duo*P2_duo+D_duo*( error_duo-lasterror_duo)+imu660ra_gyro_z*D2_duo;   //
    lasterror_duo=error_duo;
    if(duty_duo>0)     duty_duo*=1.08;
    if( duty_duo>limit_duo+5)
    {
        duty_duo=limit_duo+5;
    }
    else if( duty_duo<-limit_duo)
    {
        duty_duo=-limit_duo;
    }


    pwm_set_duty(SERVO_MOTOR_PWM,897*6-duty_duo*6 );   //mid:885   left:950  right:810
}

