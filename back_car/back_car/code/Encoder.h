/*
 * Encoder.h
 *
 *  Created on: 2025Äê1ÔÂ15ÈÕ
 *      Author: Linzekai
 */

#ifndef CODE_ENCODER_H_
#define CODE_ENCODER_H_
#include "zf_common_headfile.h"

#define ENCODER_2                   (TIM2_ENCODER)
#define ENCODER_2_A                 (TIM2_ENCODER_CH1_P33_7)
#define ENCODER_2_B                 (TIM2_ENCODER_CH2_P33_6)

#define ENCODER_4                   (TIM6_ENCODER)
#define ENCODER_4_A                 (TIM6_ENCODER_CH1_P20_3)
#define ENCODER_4_B                 (TIM6_ENCODER_CH2_P20_0)

extern int16 encoder_data_L;
extern int16 encoder_data_R;

void Get_Encoder(void);
#endif /* CODE_ENCODER_H_ */
