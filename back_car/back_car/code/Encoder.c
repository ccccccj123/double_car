/*
 * Encoder.c
 *
 *  Created on: 2025年1月15日
 *      Author: Linzekai
 */
#include "Encoder.h"
int16 encoder_data_L = 0;
int16 encoder_data_R = 0;
void Get_Encoder(void)
{
    encoder_data_L = -encoder_get_count(ENCODER_2);                              // 获取编码器计数
    sum3+=encoder_data_L;
    encoder_data_L =encoder_data_L*1.759;
    //KAL_templ_pluse=KalmanFilter(encoder_data_L);
    encoder_clear_count(ENCODER_2);                                             // 清空编码器计数

    encoder_data_R = encoder_get_count(ENCODER_4);                              // 获取编码器计数
    sum3+=encoder_data_R;
    encoder_data_R =encoder_data_R*1.759;
    //KAL_tempr_pluse=KalmanFilter2(encoder_data_R);
    encoder_clear_count(ENCODER_4);                                             // 清空编码器计数
    if(start_flag==0 && sum3>3000)
    {
        start_flag=1;
    }
}

