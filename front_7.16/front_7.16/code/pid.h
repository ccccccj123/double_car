#ifndef CODE_PID_H_
#define CODE_PID_H_
#include "zf_common_headfile.h"


typedef struct
{
        float target;
        float ek;
        float ek1;
        float ek2;
        float kp,kp2,ki,kd,kd2;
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

}PIDinit;

extern PIDinit pid_init;

void PID_init(void);

float PID_Roll_Speed(float nowdata,float target);
float PID_Speedl(float nowdata, float target);
float PID_Speedr(float nowdata, float target);
float PID_turn(float error);
float PID_yaw_Speed(float nowdata, float target);
#endif /* CODE_PID_H_ */
