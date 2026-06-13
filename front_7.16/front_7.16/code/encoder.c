#include "encoder.h"

encoderdata encoder;
uint32_t S=0;
void Getencoder(void)
{

    encoder.left = -encoder_get_count(TIM2_ENCODER);                                  // 采集对应编码器数据
    sum1+=encoder.left;
    if(start<4){
        sums1+=encoder.left;
    }
    encoder.left=encoder.left*1.759/0.4;
    S+=encoder.left;
    encoder_clear_count(TIM2_ENCODER);                                          // 清除对应计数

    encoder.right = encoder_get_count(TIM6_ENCODER);                                  // 采集对应编码器数据
    sum2+=encoder.right;
    if(start<4){
        sums2+=encoder.right;
    }
    encoder.right=encoder.right*1.759/0.4;
    S+=encoder.right;
    encoder_clear_count(TIM6_ENCODER);                                          // 清除对应计数



    sum3=sum1+sum2;
    sums3=sums1+sums2;
    if(sum1>=40000)
          {
             sum1=0;
          }
          if(sum2>=40000)
          {
             sum2=0;
          }
          if(sum3>=80000)
        {
                sum3=0;
            }

          if(start==0&&sums3>1000){
              start=1;
          }
          else if(start==1&&sums3>5000){
              start=2;
          }
          else if(start==2&&sums3>8000){
              start=3;
          }
          else if(start==3&&sums3>12000){
              start=4;
          }
}

