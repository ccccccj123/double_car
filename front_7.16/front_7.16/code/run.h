#ifndef CODE_RUN_H_
#define CODE_RUN_H_
#include "zf_common_headfile.h"

extern float enco1;
extern float enco2;
extern int speed1;
extern int speed2;
extern int speed_target,Tduty,speed_dutyl,speed_dutyr,speed_target_r,speed_target_l;
extern float turn_output;
extern int mid_error;
extern int stop_flag;
extern int imu6;
extern uint8 Start_Drive;
void CH1_LOOP(void);
void test(void);


#endif /* CODE_RUN_H_ */
