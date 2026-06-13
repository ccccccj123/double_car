/*
 * Image.h
 *
 *  Created on: 2025Äê1ÔÂ13ÈÕ
 *      Author: Linzekai
 */

#ifndef CODE_IMAGE_H_
#define CODE_IMAGE_H_
#include "zf_common_headfile.h"

extern uint8 Threshold;

extern uint8 binarization[MT9V03X_H][MT9V03X_W];
extern uint8 center_x1,center_y1,center_x2,center_y2;
extern int8 X_Error,Y_Error,KAL_Y_Error,KAL_X_Error;
extern bool Stop1_Flag;
extern bool Stop2_Flag;
extern uint8 White_point1,White_point2;
extern uint8 Target_Y,Target_X;
void Binarization(uint8 value);
void Find_White_Area_Center(void);
#endif /* CODE_IMAGE_H_ */
