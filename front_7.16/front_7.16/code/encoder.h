#ifndef CODE_ENCODER_H_
#define CODE_ENCODER_H_
#include "zf_common_headfile.h"

typedef struct
{
     int  left,
          right;
}encoderdata;

extern encoderdata encoder;
extern uint32_t S;
void Getencoder(void);


#endif /* CODE_ENCODER_H_ */
