/*
 * Drive.c
 *
 *  Created on: 2025年1月15日
 *      Author: Linzekai
 */
#include "Drive.h"
int input_speed_R,input_speed_L;
int last_error_R=0,last_last_error_R=0,last_error_L=0,last_last_error_L=0;
int32 pwmout_L=0,pwmout_R=0;
int error_R,d_error_R,dd_error_R;
int error_L,d_error_L,dd_error_L;
int set_speedr=0,set_speedl=0;
float P_dian=9.4;    //85 15 40  //250 14 70     20
float I_dian=0.94;//0.6
int D_dian=0;
uint8 P_distance=16;
uint8 D_distance=9;
uint16 Set_Speed=300;
bool Start_Flag=FALSE;
int32 sum1,sum2,sum3;
int start_flag=0;
float turn=0;
float KAL_P=2.0; //估算协方差
float KAL_G=0.0; //卡尔曼增益
float KAL_Q=0.3f; //过程噪声协方差,Q增大，动态响应变快，收敛稳定性变坏
float KAL_R=0.3f; //测量噪声协方差,R增大，动态响应变慢，收敛稳定性变好
int16 KAL_Output=0.0; //卡尔曼滤波器输出

float KAL_P2=0.02; //估算协方差
float KAL_G2=0.0; //卡尔曼增益
float KAL_Q2=0.70f; //过程噪声协方差,Q增大，动态响应变快，收敛稳定性变坏
float KAL_R2=200; //测量噪声协方差,R增大，动态响应变慢，收敛稳定性变好
int16 KAL_Output2=0.0; //卡尔曼滤波器输出
int16 KAL_templ_pluse=0;
int16 KAL_tempr_pluse=0;
int stop_flag=0;
int8 Multiple[19][19]={//-87~-68 -67~-48 -47~-28    -27~-8    -7~7    8~27    28~47   48~67  68~93 94~101       X
                            {5,5,     5,5,     6,6,    7,7,   8,8,  7,7,  6,6,  5,5,   5,5,  5},   //9
                            {5,5,     5,5,     6,6,    7,7,   8,8,  7,7,  6,6,  5,5,   5,5,  5},   //8
                            {5,5,     5,5,     6,6,    7,7,   8,8,  7,7,  6,6,  5,5,   5,5,  5},   //7
                            {4,4,     4,4,     5,5,    6,6,   7,7,  6,6,  5,5,  4,4,   4,4,  4},   //6
                            {4,4,     4,4,     5,5,    6,6,   7,7,  6,6,  5,5,  4,4,   4,4,  4},   //5
                            {3,3,     3,3,     4,4,    5,5,   6,6,  5,5,  4,4,  3,3,   3,3,  3},   //4
                            {3,3,     3,3,     4,4,    5,5,   6,6,  5,5,  4,4,  3,3,   3,3,  3},   //3
                            {2,2,     2,2,     3,3,    4,4,   5,5,  4,4,  3,3,  2,2,   2,2,  2},   //2
                            {2,2,     2,2,     3,3,    4,4,   5,5,  4,4,  3,3,  2,2,   2,2,  2},   //1
                            {0,0,     0,0,     0,0,    0,0,   0,0,  0,0,  0,0,  0,0,   0,0,  0},   //0
                            {2,2,     2,2,     3,3,    4,4,   5,5,  4,4,  3,3,  2,2,   2,2,  2},   //-1
                            {2,2,     2,2,     3,3,    4,4,   5,5,  4,4,  3,3,  2,2,   2,2,  2},   //-2
                            {3,3,     3,3,     4,4,    5,5,   6,6,  5,5,  4,4,  3,3,   3,3,  3},   //-3
                            {3,3,     3,3,     4,4,    5,5,   6,6,  5,5,  4,4,  3,3,   3,3,  3},   //-4
                            {4,4,     4,4,     5,5,    6,6,   7,7,  6,6,  5,5,  4,4,   4,4,  4},   //-5
                            {4,4,     4,4,     5,5,    6,6,   7,7,  6,6,  5,5,  4,4,   4,4,  4},   //-6
                            {5,5,     5,5,     6,6,    7,7,   8,8,  7,7,  6,6,  5,5,   5,5,  5},   //-7
                            {5,5,     5,5,     6,6,    7,7,   8,8,  7,7,  6,6,  5,5,   5,5,  5},   //-8
                            {5,5,     5,5,     6,6,    7,7,   8,8,  7,7,  6,6,  5,5,   5,5,  5},   //-9
};

PIDinit pid_init;

/**
 * @brief PID参数初始化
 * 可以把每个PID的参数都放在这里
 **/
void PID_init(void)//初始化所有参数
{
//    //yaw轴角速度 位置式
//    pid_init.pid_yaw_speed.target   = 0;
//    pid_init.pid_yaw_speed.ek       = 0;
//    pid_init.pid_yaw_speed.ek1      = 0;
//    pid_init.pid_yaw_speed.ek2      = 0;
//    pid_init.pid_yaw_speed.kp       = 1;//10
//    pid_init.pid_yaw_speed.ki       = 0;
//    pid_init.pid_yaw_speed.kd       = 0;
//    pid_init.pid_yaw_speed.integral = 0;
//    pid_init.pid_yaw_speed.output   = 0;
//
//    //速度环 增量式
    pid_init.pid_speedl.target   = 0;
    pid_init.pid_speedl.ek       = 0;
    pid_init.pid_speedl.ek1      = 0;
    pid_init.pid_speedl.ek2      = 0;
    pid_init.pid_speedl.kp       = P_dian;
    pid_init.pid_speedl.ki       = I_dian;
    pid_init.pid_speedl.kd       = D_dian;
    pid_init.pid_speedl.integral = 0;
    pid_init.pid_speedl.output   = 0;
    pid_init.pid_speedl.inner_output = 0;
    //速度环 增量式
    pid_init.pid_speedr.target   = 0;
    pid_init.pid_speedr.ek       = 0;
    pid_init.pid_speedr.ek1      = 0;
    pid_init.pid_speedr.ek2      = 0;
    pid_init.pid_speedr.kp       = P_dian;
    pid_init.pid_speedr.ki       = I_dian;
    pid_init.pid_speedr.kd       = D_dian;
    pid_init.pid_speedr.integral = 0;
    pid_init.pid_speedr.output   = 0;
    pid_init.pid_speedr.inner_output = 0;
    //距离环 位置式
    pid_init.pid_distance.target   = 0;
    pid_init.pid_distance.ek       = 0;
    pid_init.pid_distance.ek1      = 0;
    pid_init.pid_distance.ek2      = 0;
    pid_init.pid_distance.kp       = P_distance;//
    pid_init.pid_distance.ki       = 0;
    pid_init.pid_distance.kd       = D_distance;//
    pid_init.pid_distance.integral = 0;
    pid_init.pid_distance.output   = 0;
}


void Motor_Drive(void)
{
    if(Start_Flag==FALSE)
    {
        set_speedr=0;
        set_speedl=0;
    }
    if(Start_Flag==FALSE && ( Y_Error==12 ||Y_Error==11 ||Y_Error==10 ) )//&&Stop1_Flag==FALSE && Stop2_Flag==FALSE
    {
        Start_Flag=TRUE;
        sum3=0;
    }
    if(Start_Flag==TRUE)
    {
        if(stop_flag!=0)
         {
             set_speedr=0;
             set_speedl=0;
         }
        else{
            if(abs(Y_Error)<=9)
            {
                set_speedr=Set_Speed-Y_Error*Multiple[(9-Y_Error)][((89+X_Error)/10)];
                set_speedl=Set_Speed-Y_Error*Multiple[(9-Y_Error)][((89+X_Error)/10)];
            }
            else
            {
                set_speedr=Set_Speed-Y_Error*10;
                set_speedl=Set_Speed-Y_Error*10;
            }
//        if(abs(X_Error)<5)
//        {
//            set_speedr=Set_Speed+8-Y_Error*10;
//            set_speedl=Set_Speed+8-Y_Error*10;
//        }
//        else if(abs(X_Error)<10 && abs(X_Error)>=5)
//        {
//            set_speedr=Set_Speed+4-Y_Error*7;
//            set_speedl=Set_Speed+4-Y_Error*7;
//        }
//        else
//        {
//            set_speedr=Set_Speed-Y_Error*4;
//            set_speedl=Set_Speed-Y_Error*4;
//        }
        if(duty_duo>=0) set_speedr*=(1-0.6*tan(0.5*duty_duo*3.1416/180));   //0.574   0.43
        if(duty_duo<0)  set_speedl*=(1+0.6*tan(0.5*duty_duo*3.1416/180));
        }
    }
    input_speed_L=encoder_data_L;
    input_speed_R=encoder_data_R;
    error_R =set_speedr - input_speed_R;
    d_error_R=error_R-last_error_R;
    dd_error_R = -2*last_error_R+error_R+last_last_error_R;
    pwmout_R+=P_dian*d_error_R +I_dian*error_R+D_dian*dd_error_R;
    last_last_error_R=last_error_R;
    last_error_R = error_R;
    if(pwmout_R>6000){
        pwmout_R=6000;
    }
    else if(pwmout_R<-6000){
    pwmout_R=-6000;
    }
    if(pwmout_R>=0)
    {
        gpio_set_level(DIR_R1, GPIO_LOW);
        pwm_set_duty(PWM_R1, pwmout_R);
    }
    else
    {
        gpio_set_level(DIR_R1, GPIO_HIGH);
        pwm_set_duty(PWM_R1, -pwmout_R);
    }
    error_L =set_speedl - input_speed_L;
    d_error_L=error_L-last_error_L;
    dd_error_L= -2*last_error_L+error_L+last_last_error_L;
    pwmout_L+=P_dian*d_error_L +I_dian*error_L+D_dian*dd_error_L;
    last_last_error_L=last_error_L;
    last_error_L = error_L;
    if(pwmout_L>6000){
        pwmout_L=6000;
     }
    else if(pwmout_L<-6000){
        pwmout_L=-6000;
    }
    if(pwmout_L>=0)
    {
        gpio_set_level(DIR_L1, GPIO_HIGH);
        pwm_set_duty(PWM_L1, pwmout_L);
    }
    else
    {
        gpio_set_level(DIR_L1, GPIO_LOW);
        pwm_set_duty(PWM_L1, -pwmout_L);
    }



}
/**
 * @brief 增量式PID
 * nowdata是当前数据，target是目标值
 * 积分项一般不需要限幅，只需要对输出限幅
 */
//速度环 增量式
float PID_Speedl(float nowdata, float target)//增量式速度环
{
    pid_init.pid_speedl.ek = target - nowdata;
    pid_init.pid_speedl.inner_output +=  pid_init.pid_speedl.kp * (pid_init.pid_speedl.ek - pid_init.pid_speedl.ek1) +
                                 pid_init.pid_speedl.ki * pid_init.pid_speedl.ek ;

    pid_init.pid_speedl.ek2 = pid_init.pid_speedl.ek1;
    pid_init.pid_speedl.ek1 = pid_init.pid_speedl.ek;

    if(start_flag==0)
    {
       if(pid_init.pid_speedl.inner_output>1000)
       {
           pid_init.pid_speedl.inner_output=1000;
       }
    }
    if(pid_init.pid_speedl.inner_output >0)
        pid_init.pid_speedl.output=((pid_init.pid_speedl.inner_output*3.5)+1100);
    else  pid_init.pid_speedl.output=(pid_init.pid_speedl.inner_output*3.5);

    // 限幅
    if (pid_init.pid_speedl.output > 8000)
        pid_init.pid_speedl.output = 8000;
    if (pid_init.pid_speedl.output < -8000)
        pid_init.pid_speedl.output = -8000;
    return pid_init.pid_speedl.output;
}

float PID_Speedr(float nowdata, float target)//增量式速度环
{
    pid_init.pid_speedr.ek = target - nowdata;
    pid_init.pid_speedr.inner_output +=  pid_init.pid_speedr.kp * (pid_init.pid_speedr.ek - pid_init.pid_speedr.ek1) +
                                 pid_init.pid_speedr.ki * pid_init.pid_speedr.ek ;

    pid_init.pid_speedr.ek2 = pid_init.pid_speedr.ek1;
    pid_init.pid_speedr.ek1 = pid_init.pid_speedr.ek;

    if(start_flag==0)
    {
       if(pid_init.pid_speedr.inner_output>1000)
       {
           pid_init.pid_speedr.inner_output=1000;
       }
    }

    if(pid_init.pid_speedr.output >0)
        pid_init.pid_speedr.output=((pid_init.pid_speedr.inner_output*3.5)+1100);
    else  pid_init.pid_speedr.output=(pid_init.pid_speedr.inner_output*3.5);

    // 限幅
    if (pid_init.pid_speedr.output > 8000)
        pid_init.pid_speedr.output = 8000;
    if (pid_init.pid_speedr.output < -8000)
        pid_init.pid_speedr.output = -8000;
    return pid_init.pid_speedr.output;
}

float PID_Distance(float nowdata, float target)//位置式距离环
{
    pid_init.pid_distance.ek = target-nowdata;
    pid_init.pid_distance.integral += pid_init.pid_distance.ek;
    pid_init.pid_distance.output = pid_init.pid_distance.kp * pid_init.pid_distance.ek +
                               pid_init.pid_distance.ki * pid_init.pid_distance.integral +
                               pid_init.pid_distance.kd * (pid_init.pid_distance.ek - pid_init.pid_distance.ek1);

    pid_init.pid_distance.ek1 = pid_init.pid_distance.ek;

    // 角度环限幅
    if (pid_init.pid_distance.output > (Set_Speed-40))
       pid_init.pid_distance.output = (Set_Speed-40);
  if (pid_init.pid_distance.output < -(Set_Speed-40))
       pid_init.pid_distance.output = -(Set_Speed-40);

    return pid_init.pid_distance.output;
}
void Motor(void)
{
    if(Start_Flag==FALSE)
    {
        set_speedr=0;
        set_speedl=0;
    }
    if(Start_Flag==FALSE && (center_y2-center_y1)>=22 && (center_y2-center_y1)<=24)//(Y_Error==11 ||Y_Error==10|| Y_Error==9 )    &&Stop1_Flag==FALSE && Stop2_Flag==FALSE
    {
        Start_Flag=TRUE;
        sum3=0;
    }
    if(Start_Flag==TRUE)
    {
        set_speedr = Set_Speed + PID_Distance( (center_y2-center_y1) , Target_Y);
        set_speedl = Set_Speed + PID_Distance( (center_y2-center_y1) , Target_Y);
//        if(abs(X_Error)<5)
//        {
//            set_speedr=Set_Speed+8-Y_Error*9;
//            set_speedl=Set_Speed+8-Y_Error*9;
//        }
//        else if(abs(X_Error)<10 && abs(X_Error)>=5)
//        {
//            set_speedr=Set_Speed+4-Y_Error*12;
//            set_speedl=Set_Speed+4-Y_Error*12;
//        }
//        else
//        {
//            set_speedr=Set_Speed-Y_Error*14;
//            set_speedl=Set_Speed-Y_Error*14;
//        }
//        if(abs(Y_Error)<=9)
//        {
//            set_speedr=Set_Speed-(Y_Error*Multiple[(9-Y_Error)][((89+X_Error)/10)]*1.759);
//            set_speedl=Set_Speed-(Y_Error*Multiple[(9-Y_Error)][((89+X_Error)/10)]*1.759);
//        }
//        else
//        {
//            set_speedr=Set_Speed-Y_Error*18;
//            set_speedl=Set_Speed-Y_Error*18;
//        }
        if(stop_flag!=0)
        {
            set_speedr=0;
            set_speedl=0;
            pwm_set_duty(ATOM2_CH0_P33_10,1000);
        }
        else
        {
            set_speedr=set_speedr+0.5*abs(X_Error);
            set_speedl=set_speedl+0.5*abs(X_Error);
            if(duty_duo>=0)
                {
                    set_speedr*=(1-0.6*tan(0.5*duty_duo*3.1416/180));   //0.574   0.43
//                    set_speedl*=(1+0.2*tan(0.5*duty_duo*3.1416/180));
                }
            if(duty_duo<0)
                {
//                    set_speedr*=(1-0.2*tan(0.5*duty_duo*3.1416/180));
                    set_speedl*=(1+0.6*tan(0.5*duty_duo*3.1416/180));
                }
        }
    }
    pwmout_L=(int)PID_Speedl(encoder_data_L,set_speedl);
    pwmout_R=(int)PID_Speedr(encoder_data_R,set_speedr);

    if(pwmout_R>=0)
    {
        gpio_set_level(DIR_R1, GPIO_LOW);
        pwm_set_duty(PWM_R1, pwmout_R);
    }
    else
    {
        gpio_set_level(DIR_R1, GPIO_HIGH);
        pwm_set_duty(PWM_R1, -pwmout_R);
    }

    if(pwmout_L>=0)
    {
        gpio_set_level(DIR_L1, GPIO_HIGH);
        pwm_set_duty(PWM_L1, pwmout_L);
    }
    else
    {
        gpio_set_level(DIR_L1, GPIO_LOW);
        pwm_set_duty(PWM_L1, -pwmout_L);
    }
}


int16 KalmanFilter(float input)
{
    //估算协方差方程：当前 估算协方差 = 上次更新 协方差 + 过程噪声协方差
    KAL_P = KAL_P + KAL_Q;

    //卡尔曼增益方程：当前 卡尔曼增益 = 当前 估算协方差 / （当前 估算协方差 + 测量噪声协方差）
    KAL_G = KAL_P / (KAL_P + KAL_R);

    //更新最优值方程：当前 最优值 = 当前 估算值 + 卡尔曼增益 * （当前 测量值 - 当前 估算值）
    KAL_Output = KAL_Output + KAL_G * (input - KAL_Output); //当前 估算值 = 上次 最优值

    //更新 协方差 = （1 - 卡尔曼增益） * 当前 估算协方差。
    KAL_P = (1 - KAL_G) * KAL_P;

}




int16 KalmanFilter2(float input2)
{
    //估算协方差方程：当前 估算协方差 = 上次更新 协方差 + 过程噪声协方差
    KAL_P2 = KAL_P2+ KAL_Q2;

    //卡尔曼增益方程：当前 卡尔曼增益 = 当前 估算协方差 / （当前 估算协方差 + 测量噪声协方差）
    KAL_G2 = KAL_P2 / (KAL_P2 + KAL_R2);

    //更新最优值方程：当前 最优值 = 当前 估算值 + 卡尔曼增益 * （当前 测量值 - 当前 估算值）
    KAL_Output2 = KAL_Output2 + KAL_G2 * (input2 - KAL_Output2); //当前 估算值 = 上次 最优值

    //更新 协方差 = （1 - 卡尔曼增益） * 当前 估算协方差。
    KAL_P2 = (1 - KAL_G2) * KAL_P2;

     return KAL_Output2;
}

