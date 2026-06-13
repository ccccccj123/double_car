/*
 * Image.c
 *
 *  Created on: 2025年1月13日
 *      Author: Linzekai
 */
#include "Image.h"
#define image      Image_Use
uint8 Threshold=200;
int Image_Use[60][90];
int line,list,actual;
uint8 Target_Y=26,Target_X=88;
uint8 binarization[MT9V03X_H][MT9V03X_W];
uint8 center_x1=89;//返回白色区域的x,y坐标
uint8 center_y1=21;//返回白色区域的x,y坐标
uint8 center_x2=89;//返回白色区域的x,y坐标
uint8 center_y2=38;//返回白色区域的x,y坐标
uint8 Last_center_x1,Last_center_y1,Last_center_x2,Last_center_y2;
int8 X_Error=0,Y_Error=0,Last_Y_Error=0,KAL_Y_Error=0,KAL_X_Error=0;
bool Stop1_Flag=FALSE;
bool Stop2_Flag=FALSE;
uint8 White_point1=0,White_point2=0;
void Binarization(uint8 value)//二值化
{
   // int Threshold=140;
    //dajinfa();
    for(i=0;i<MT9V03X_H;i++)
     {
        for(j=0;j<MT9V03X_W;j++)
        {
           if(mt9v03x_image[i][j]<=value)
           {
               binarization[i][j]=0;//黑色
           }
           else if(mt9v03x_image[i][j]>value)
           {
               binarization[i][j]=255;//白色
           }
        }
     }
}

void Find_White_Area_Center(void)
{
    //Binarization(200);
    int32_t total_white_pixels1 = 0;
    int32_t sum_x1 = 0, sum_y1 = 0;
    int32_t total_white_pixels2 = 0;
    int32_t sum_x2 = 0, sum_y2 = 0;
    Last_center_x1=center_x1;
    Last_center_y1=center_y1;
    Last_center_x2=center_x2;
    Last_center_y2=center_y2;
    for (int32_t y = center_y1-10; y <center_y1+10 && y<center_y2-3; y++)
    {
        if(y<=0) continue;
        for (int32_t x = center_x1-10; x < center_x1+10; x++)
        {
            if(x<=0 || x>MT9V03X_W) continue;
            if (binarization[y][x] == 255)  // 如果当前像素是白色
            {
                sum_x1 += x;
                sum_y1 += y;
                total_white_pixels1++;
            }
        }

    }
    for (int32_t y = center_y1+5; y <center_y2+10; y++)
    {
        if(y>MT9V03X_H) break;
        for (int32_t x = center_x2-10; x < center_x2+10; x++)
        {
            if(x<=0 || x>MT9V03X_W) continue;
            if (binarization[y][x] == 255)  // 如果当前像素是白色
            {
                sum_x2 += x;
                sum_y2 += y;
                total_white_pixels2++;
            }
        }
    }
    // 计算白色区域的中心点
    if(total_white_pixels1!=0)
    {
        center_x1 = sum_x1 / total_white_pixels1;  // x1 坐标的平均值
        center_y1 = sum_y1 / total_white_pixels1;  // y1 坐标的平均值
        White_point1=total_white_pixels1;
    }
    else
    {
                sum_x1=0;
                sum_y1=0;
                total_white_pixels1=0;
                for (int32_t y = 0; y <MT9V03X_H/2 ; y++)
                {
                    for (int32_t x = 0; x <MT9V03X_W ; x++)
                    {
                        if (binarization[y][x] == 255)
                        {
                            sum_x1 += x;
                            sum_y1 += y;
                            total_white_pixels1++;
                        }
                    }
                }
                // 计算白色区域的中心点
                if(total_white_pixels1!=0)
                {
                    center_x1 = sum_x1 / total_white_pixels1;  // x1 坐标的平均值
                    center_y1 = sum_y1 / total_white_pixels1;  // y1 坐标的平均值
                    White_point1=total_white_pixels1;
                }
    }
    // 计算白色区域的中心点
    if( total_white_pixels2!=0 )
    {
        center_x2 = sum_x2 / total_white_pixels2;  // x2 坐标的平均值
        center_y2 = sum_y2 / total_white_pixels2;  // y2 坐标的平均值
        White_point2=total_white_pixels2;
    }
    else
    {
                sum_x2=0;
                sum_y2=0;
                total_white_pixels2=0;
                for (int32_t y = MT9V03X_H/2; y <MT9V03X_H ; y++)
                {
                    for (int32_t x = 0; x <MT9V03X_W ; x++)
                    {
                        if (binarization[y][x] == 255)
                        {
                            sum_x2 += x;
                            sum_y2 += y;
                            total_white_pixels2++;
                        }
                    }
                }
                // 计算白色区域的中心点
                if( total_white_pixels2!=0 )
                {
                    center_x2 = sum_x2 / total_white_pixels2;  // x2 坐标的平均值
                    center_y2 = sum_y2 / total_white_pixels2;  // y2 坐标的平均值
                    White_point2=total_white_pixels2;
                }
    }

//    if(Stop1_Flag==TRUE && Stop2_Flag==TRUE)
//        Start_Flag=FALSE;
    if(center_x1>MT9V03X_W)
        center_x1=Last_center_x1;
    if(center_y1>MT9V03X_H/2)
        center_y1=Last_center_y1;
    if(center_x2>MT9V03X_W)
        center_x2=Last_center_x2;
    if(center_y2>MT9V03X_H || center_y2<MT9V03X_H/2)
        center_y2=Last_center_y2;
    Last_Y_Error=Y_Error;
    Y_Error=(center_x1+center_x2)/2-Target_X;
    X_Error=(center_y2-center_y1)-Target_Y;
//    KAL_X_Error=KalmanFilter(X_Error);
//    if(abs(X_Error)>25)         Y_Error=(center_y2-center_y1)-25;
//    else if(abs(X_Error)>20)    Y_Error=(center_y2-center_y1)-23;
//    else                        Y_Error=(center_y2-center_y1)-20;
    if(White_point1 <10 && White_point2<10 && sum3>100000 && abs(X_Error)<10 && Y_Error>(Target_Y))
    {
        stop_flag=1;
    }
}
