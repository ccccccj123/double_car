#ifndef ALGORITHM_IMAGE_H_
#define ALGORITHM_IMAGE_H_
#include "zf_common_headfile.h"

//typedef   signed          char int8;
//typedef   signed short     int int16;
//typedef   signed           int int32;
//typedef unsigned          char uint8;
//typedef unsigned short     int uint16;
//typedef unsigned           int uint32;


//宏定义
#define image_h 120//图像高度
#define image_w 180//图像宽度

#define white_pixel 255
#define black_pixel 0

#define bin_jump_num    1//跳过的点数
#define border_max  image_w-2 //边界最大值
#define border_min  1   //边界最小值
extern uint8 original_image[image_h][image_w];
extern uint8 bin_image[image_h][image_w];//图像数组
extern uint8 Finish_Flag; //处理完成标识位
extern uint32 image_process_time;   //图像处理时间
extern int left[120];
extern int right[120];
extern int middle[120];
extern int Image_Use[65][95];

extern void image_process(void);


void binaryzation(void);
void IPS_show(void);
float absolute(float z);
void right_straight(void);
void Addingline1( uint8 choice, uint8 startX, uint8 startY);
void Addingline( uint8 choice, uint8 startX, uint8 startY, uint8 endX, uint8 endY);
void Addingline2( uint8 choice, uint8 startX, uint8 startY);
void Element_recognition(void);
uint8 OtsuThreshold(uint8 *image, uint16 col, uint16 row);
void advanced_regression(int type, int startline1, int endline1, int startline2, int endline2);
int Judgment_symbol(float x, float y);
void Lower_left(void);
void Lower_right(void);
void Upper_left(void);
void Upper_right(void);
extern int  middle[120];
extern uint8 imagaaa[1][1];
extern uint8 threshold_value;

void dajinfa(void);
extern int set_speed;
extern int Threshold;
extern int rightline[70], leftline[70], middleline[70],zhong[70],piancha[70],pian[70];
extern int set_speedr,set_speedl;
extern int shizi_flag,yuanhuan,yuanhuanr,yuanhuan2_1;//huan2_ok;
extern int piancha_z,pian_in;
extern int sum1,sum2,sum3, sumx,sumy,sumz;
extern int sums1,sums2,sums3;
extern int abc;
extern int shizi_flag;
extern int Longest_White_Column_x,Longest_x,Longest_White_Column;
extern int start;
extern int count_ting;
extern int ting_flag;
extern int baohupandin;
extern int piany;
extern int ave_speed;
extern int xline;
extern int zhidao_flag;
extern int chong;
extern int long_or,i;
extern int dajin_a;

extern int fuya_pwm;
extern int fuya_max;
extern int jiasu_xishu;

void Get_Use_Image();
void erzhihua();
void Bin_Image_Filter (void);
void saoxian2();
void shizi_panduan();
void piancha2();
void max_white();
void shizi2();



#endif /* ALGORITHM_IMAGE_H_ */
