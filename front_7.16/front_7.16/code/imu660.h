#ifndef CODE_IMU660_H_
#define CODE_IMU660_H_
#include "zf_common_headfile.h"

typedef struct
{
        float ax;
        float ay;
        float az;
        int gx;
        int gy;
        int gz;
}imudata;

extern imudata imu660ra;
void Getimu660(void);

#endif /* CODE_IMU660_H_ */
