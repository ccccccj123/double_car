#include "image.h"

#define White 255
#define Black 0

#define Left 1
#define Right 2

int x,y;
float parameterB,parameterA;   //y=parameterB*x+parameterA
int left[120]={2};
int right[120]={185};
int middle[120]={93};
int Endline=1;
int WhiteNum=0;
int X1,Y1;//左下补线点（圆环）
uint8 right_lost_num=0;
uint8 left_lost_num=0;
uint8 imagaaa[1][1];
uint8 threshold_value=175;
uint32 image_process_time=0;   //图像处理时间

uint8 Right_straight_flag=0; //右直线
uint8 Left_straight_flag=0; //左直线

uint8 annulus_L_Flag=0;       //左圆环
uint8 annulus_R_Flag=0;       //右圆环
uint8 annulus_L_memory=0;     //左圆环计步
uint8 annulus_R_memory=0;     //右圆环计步

uint8 zebra_crossing_flag=0;//斑马线
uint8 Left_garage_flag=0; //左车库
uint8 Left_garage_memory=0;//左车库计步

//圆环凸起点
uint8 roundabout_X=0;
uint8 roundabout_Y=0;
uint8 roundabout_Flag=0;

//出环识别点
uint8 Exit_loop_X=0;
uint8 Exit_loop_Y=0;
uint8 Exit_loop_Flag=0;

uint8 Crossroad_Flag=0;      //十字
uint8 Crossroad_memory=0;     //十字计步
uint8 Finish_Flag=0; //处理完成标识位
//丢线
uint8 Lost_left_Flag=0;
uint8 Lost_right_Flag=0;
uint8 Lost_point_L_scan_line=0;
uint8 Lost_point_R_scan_line=0;

//左下拐点
uint8 Lower_left_inflection_X =0;
uint8 Lower_left_inflection_Y =0;
uint8 Lower_left_inflection_Flag=0;

//右下拐点
uint8 Lower_right_inflection_X =0;
uint8 Lower_right_inflection_Y =0;
uint8 Lower_right_inflection_Flag=0;

//左上拐点
uint8 Upper_left_inflection_X =0;
uint8 Upper_left_inflection_Y =0;
uint8 Upper_left_inflection_Flag=0;

//右上拐点
uint8 Upper_right_inflection_X =0;
uint8 Upper_right_inflection_Y =0;
uint8 Upper_right_inflection_Flag=0;



#define image      Image_Use
int sumx,sumy,sumz;
int x_m=0,y_m=0,z_m=0;

int count_bao=0;
int baohupandin=0;
int podaopandin=0;

int Image_Use[65][95];

int Threshold;

float P_duo=1.24,P2_duo=0.04,D_duo=0.55,D2_duo=0.39;   //1.24  0.04  0.55  0.39
int limit_duo;
float duty_duo;
int error_duo=0,lasterror_duo=0;

int i,j;
int line,list,actual;
int zhong[70],piancha[70],pian[70];
int rightline[70];
int leftline[70];
int middleline[70];
int middleline_chushihua=0;
int mubiao1,mubiao2,mubiao3,mubiao4,mubiao5,mubiao6;
int piancha_z=0,last_pianchaz=0,pian_in=0,pian_out=0;//lastpiancha_z=0.0;
float piancha_jia;

int error_pian=0,last_error_pian=0;


int encoder_data_R=0;
int encoder_data_L=0;
int last_encoder_data_R=0,last_encoder_data_L=0;
int sum1=0,sum2=0,sum3=0;
int sums1=0,sums2=0,sums3=0;
int input_speed_R,input_speed_L;
int pwmout_R=0,last_error_R=0,last_last_error_R=0;
int pwmout_L=0,last_error_L=0,last_last_error_L=0;
int error_R,d_error_R,dd_error_R;
int error_L,d_error_L,dd_error_L;

float D2_dian=0;
int set_speedr=100,set_speedl=100;
int dutyr,dutyl;

int point_shi1,point_shi2,shizipandin;
int m1,m2,m3,m4,n1,n2,n3,n4;

int s;
double k;
int bu[110];

float acman;

int White_Column[100],Longest_White_Column;
int Longest_White_Column_Left,Longest_White_Column_Right;
int Longest_White_Column_Left_x,Longest_White_Column_Right_x,Longest_White_Column_x;
int long_wid=0,long_or=0;

int point_1;
int point_2;
int point_3;
int point_4;
int point_5;
int yuanhuan_1=1;
int yuanhuan_2=1;
int yuanhuan=0,yuanhuan2_1=0,yuanz2=0,yuanli=0;
int yuanhuanr=0,yuanhuanr2_1=0;
int last_leftline=0,last_rightline=0,last_yuanz2=0,chuqu=0;
int a,a1,a2,a3,a4;
int b,b1,b2,b3,b4;
int c,c1,c2,c3,c4;
int d,d1,d2,d3,d4;
int e,e1,e2,e3,e4;

int weight_count;
const uint8 Weight[60]=
{
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1,              //图像最远端00 ——09 行权重
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1,              //图像最远端10 ——19 行权重
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1,              //图像最远端20 ——29 行权重
        3, 3, 4,5,6,7,8,10,15,20,              //图像最远端30 ——39 行权重
       21,23,18,15,15, 11, 11, 10,9, 8,              //图像最远端40 ——49 行权重
        7, 3, 1, 1, 1, 1, 1, 1, 1, 1,              //图像最远端50 ——59 行权重
};


int isu=0;
int xline=27;
int shizi_flag=0;
int piany=0;
int wan=0;
int mv=0,last_mv=0;
int pwmout_dian=0,pwmout_jiaosudu=0;
int set_speed=160,input_speed=0,ave_speed=375;
int last_error_jiao=0,error_jiao=0;


int P_pian=7;
float P2_pian=0;
int D_pian=0;


int set_jiao=0;
float P_jiao=1;
float I_jiao=0;
float D_jiao=0;

int P_dian=12;
float I_dian=1;
int D_dian=0;

int inner_output_r=0,inner_output_l=0;
int duty_output_r=0,duty_output_l=0;

int imu660_gz=0;

int aaaaa=0;
int abc;
int zhidao_flag=0;

int count_ting=0;
int ting_flag=0;
int chong=0;

int start=0;
int kuan=37;
int dajin_a=0;

int fuya_pwm=3000;
int fuya_max=5400;

int jiasu_xishu=10;

void buxian(int x1, int y1, int x2, int y2)//补线
 {

//     x1*=2;
//     y1*=2;
//     x2*=2;
//     y2*=2;
     k=(float)(y2-y1)/(x2-x1);
     if((y2-y1)>=(x2-x1))
     {
     for(i=y2;i>y1;i--)
              {
                 bu[i]=x2-(1/k)*(y2-i);
              }
              for(i=y2;i>y1;i--)
              {
                  image[i][bu[i]]=0;
        //          image[i][bu[i]-1]=0;
       //           ips200_draw_point     (bu[i], i ,RGB565_BLACK);
              }
     }
     if((y2-y1)<(x2-x1))
       {
       for(i=x2;i>x1;i--)
                {
                   bu[i]=y2-k*(x2-i);
                }
                for(i=x2;i>x1;i--)
                {
                    image[bu[i]][i]=0;
       //             image[bu[i]][i-1]=0;
           //         ips200_draw_point    (i, bu[i] ,RGB565_BLACK);
                }
       }
     //////////////////////////////////////
//          x1*=2;
//          y1*=2;
//          x2*=2;
//          y2*=2;
//     k=(float)(y2-y1)/(x2-x1);
//         if((y2-y1)>=(x2-x1))
//         {
//         for(i=y2;i>y1;i--)
//                  {
//                     bu[i]=x2-(1/k)*(y2-i);
//                  }
//                  for(i=y2;i>y1;i--)
//                  {
//                      ips200_draw_point     (bu[i], i ,RGB565_BLACK);
//                  }
//         }
//         if((y2-y1)<(x2-x1))
//           {
//           for(i=x2;i>x1;i--)
//                    {
//                       bu[i]=y2-k*(x2-i);
//                    }
//                    for(i=x2;i>x1;i--)
//                    {
//                        ips200_draw_point    (i, bu[i] ,RGB565_BLACK);
//                    }
//           }
 }

void dajinfa()//大津法
{
    int GrayScale=256;
              uint16 Image_Width  =180;
              uint16 Image_Height =120;
              int X;
              uint16 Y;
              uint8* data = mt9v03x_image;
              int HistGram[GrayScale];

              for (Y = 0; Y < GrayScale; Y++)
               {
                   HistGram[Y] = 0;
               }
               for (Y = 10; Y <Image_Height; Y+=2)
               {

                   for (X = 0; X < Image_Width; X+=2)
                   {
                   HistGram[(int)data[Y*Image_Width + X]]++;
                   }
               }

               uint32 Amount = 0;
               uint32 PixelBack = 0;
               uint32 PixelIntegralBack = 0;
               uint32 PixelIntegral = 0;
               int32 PixelIntegralFore = 0;
               int32 PixelFore = 0;
               double OmegaBack=0, OmegaFore=0, MicroBack=0, MicroFore=0, SigmaB=0, Sigma=0;
               int16 MinValue=0, MaxValue=0;


               for (MinValue = 0; MinValue < 256 && HistGram[MinValue] == 0; MinValue++) ;
               for (MaxValue = 255; MaxValue > MinValue && HistGram[MinValue] == 0; MaxValue--) ;


               for (Y = MinValue; Y <= MaxValue; Y++)
                {
                    Amount += HistGram[Y];
                }

                PixelIntegral = 0;
                for (Y = MinValue; Y <= MaxValue; Y++)
                {
                    PixelIntegral += HistGram[Y] * Y;
                }
                SigmaB = -1;
                for (Y = MinValue; Y < MaxValue; Y++)
                {
                      PixelBack = PixelBack + HistGram[Y];
                      PixelFore = Amount - PixelBack;
                      OmegaBack = (double)PixelBack / Amount;
                      OmegaFore = (double)PixelFore / Amount;
                      PixelIntegralBack += HistGram[Y] * Y;
                      PixelIntegralFore = PixelIntegral - PixelIntegralBack;
                      MicroBack = (double)PixelIntegralBack / PixelBack;
                      MicroFore = (double)PixelIntegralFore / PixelFore;
                      Sigma = OmegaBack * OmegaFore * (MicroBack - MicroFore) * (MicroBack - MicroFore);
                      if (Sigma > SigmaB)
                      {
                          SigmaB = Sigma;
                          Threshold = Y+dajin_a;
//                          if(Threshold<130){
//                              Threshold=130;
//                          }
//                          if(Threshold>150){
//                         Threshold=150;
//                                    }
                      }
                }
}

uint8 OtsuThreshold(uint8 *image, uint16 col, uint16 row)
{

#define GrayScale 256
    uint16 Image_Width  = col;
    uint16 Image_Height = row;
    int X; uint16 Y;
    uint8* data = image;
    int HistGram[GrayScale] = {0};

    uint32 Amount = 0;
    uint32 PixelBack = 0;
    uint32 PixelIntegralBack = 0;
    uint32 PixelIntegral = 0;
    int32 PixelIntegralFore = 0;
    int32 PixelFore = 0;
    double OmegaBack=0, OmegaFore=0, MicroBack=0, MicroFore=0, SigmaB=0, Sigma=0; // 类间方差;
    uint8 MinValue=0, MaxValue=0;
    uint8 Threshold = 0;


    for (Y = 0; Y <Image_Height; Y++) //Y<Image_Height改为Y =Image_Height；以便进行 行二值化
    {
        //Y=Image_Height;
        for (X = 0; X < Image_Width; X++)
        {
        HistGram[(int)data[Y*Image_Width + X]]++; //统计每个灰度值的个数信息
        }
    }




    for (MinValue = 0; MinValue < 256 && HistGram[MinValue] == 0; MinValue++) ;        //获取最小灰度的值
    for (MaxValue = 255; MaxValue > MinValue && HistGram[MinValue] == 0; MaxValue--) ; //获取最大灰度的值

    if (MaxValue == MinValue)
    {
        return MaxValue;          // 图像中只有一个颜色
    }
    if (MinValue + 1 == MaxValue)
    {
        return MinValue;      // 图像中只有二个颜色
    }

    for (Y = MinValue; Y <= MaxValue; Y++)
    {
        Amount += HistGram[Y];        //  像素总数
    }

    PixelIntegral = 0;
    for (Y = MinValue; Y <= MaxValue; Y++)
    {
        PixelIntegral += HistGram[Y] * Y;//灰度值总数
    }
    SigmaB = -1;
    for (Y = MinValue; Y < MaxValue; Y++)
    {
          PixelBack = PixelBack + HistGram[Y];    //前景像素点数
          PixelFore = Amount - PixelBack;         //背景像素点数
          OmegaBack = (double)PixelBack / Amount;//前景像素百分比
          OmegaFore = (double)PixelFore / Amount;//背景像素百分比
          PixelIntegralBack += HistGram[Y] * Y;  //前景灰度值
          PixelIntegralFore = PixelIntegral - PixelIntegralBack;//背景灰度值
          MicroBack = (double)PixelIntegralBack / PixelBack;//前景灰度百分比
          MicroFore = (double)PixelIntegralFore / PixelFore;//背景灰度百分比
          Sigma = OmegaBack * OmegaFore * (MicroBack - MicroFore) * (MicroBack - MicroFore);//g
          if (Sigma > SigmaB)//遍历最大的类间方差g
          {
              SigmaB = Sigma;
              Threshold = (uint8)Y;
          }
    }

   return Threshold;
}





void Get_Use_Image()
{
    short i = 0, j = 0, row = 0, line = 0;

    for (i = 0; i < MT9V03X_H; i+=2)
    {
        for (j = 0; j < MT9V03X_W; j+=2)
        {
            Image_Use[row][line] = mt9v03x_image[i][j];
            line++;
        }
        line = 0;
        row++;
    }
}
void erzhihua()//二值化
{
   // int Threshold=140;
  //  ips200_clear();
    for(i=2;i<=59;i++)
                 {
                    for(j=0;j<=89;j++)
                    {
                       if(Image_Use[i][j]<=Threshold)
                       {
                           Image_Use[i][j]=0;//黑色
            //               ips200_draw_point(j,i,RGB565_BLACK);
                       }else{
                 //      if(Image_Use[i][j]>Threshold)
                          Image_Use[i][j]=255;//白色
           //               ips200_draw_point(j,i,RGB565_WHITE);
                       }
                    }
                 }
}


void Bin_Image_Filter (void)
{
    sint16 nr; //行
    sint16 nc; //列

    for (nr = 28; nr < 59; nr++)
    {
        for (nc = 0; nc < 89; nc = nc + 1)
        {
            if ((Image_Use[nr][nc] == 0)//判断黑点上下左右是否有超过2个以上白点
                    && (Image_Use[nr - 1][nc] + Image_Use[nr + 1][nc] + Image_Use[nr][nc + 1] + Image_Use[nr][nc - 1] > (2*255)))
            {
                Image_Use[nr][nc] = 255;
            }
            else if ((Image_Use[nr][nc] == 255)//判断白点上下左右是否有超过2个以上黑点
                    && (Image_Use[nr - 1][nc] + Image_Use[nr + 1][nc] + Image_Use[nr][nc + 1] + Image_Use[nr][nc - 1] < (2*255)))
            {
                Image_Use[nr][nc] = 0;
            }
        }
    }
}
void saoxian6()//扫线
{
//middleline[line]初始赋值
    if(middleline_chushihua==0)
    {
        for(line=20;line<=58;line++)
        {
            middleline[line]=45;
        }
        middleline_chushihua=1;
    }

    for( line=20;line<=58;line++)
             {
                 for( list=middleline[line];list<=89;list++)
                 {
                    if(image[line][list]==255&&image[line][list+1]==0)
                      {
                          rightline[line]=list;
                          break;
                      }
                    if(list==89)
                      {
                          rightline[line]=89;
                      }
                 }
                 for( list=middleline[line];list>=2;list--)
                 {
                    if(image[line][list]==255&&image[line][list-1]==0)
                      {
                          leftline[line]=list;
                          middleline[line]=(rightline[line]+leftline[line])/2;
                          break;
                      }
                    if(list==2)
                      {
                          leftline[line]=0;
                          middleline[line]=(rightline[line]+leftline[line])/2;
                      }
                 }
             }

}
void saoxian()//扫线
{
    for(line=20;line<=58;line++){
     //   image[line][88]=0;
        image[line][89]=0;
        image[line][0]=0;
     //   image[line][2]=0;
    }



    for( line=20;line<=50;line++)
             {
                 for( list=43;list<=88;list++)        ////////扫右线
                 {
                    if(image[line][list]==255&&image[line][list+1]==0)
                      {
                          rightline[line]=list;
                          break;
                      }
                    if(list==88)
                      {
                        rightline[line]=88;
//                        for(i=20;i>=1;i--){
//                            if(image[line][i]==255&&image[line][i+1]==0){
//                                    rightline[line]=i;
//                                     break;
//                            }
//                            if(i==1){
//                                rightline[line]=1;
//                            }
//                        }
                      }
                 }

                 for( list=48;list>=1;list--)       ///////////////扫左线
                 {
                    if(image[line][list]==255&&image[line][list-1]==0)
                      {
                          leftline[line]=list;
                          break;
                      }
                    if(list==1)
                      {
              leftline[line]=1;
//                        for(i=70;i<=89;i++){
//                            if(image[line][i]==255&&image[line][i-1]==0)
//                               {
//                                    leftline[line]=i;
//                                    break;
//                               }
//                            if(i==89){
//                                leftline[line]=89;
//                            }
//                        }
                      }
                 }

                if(leftline[line]>=rightline[line])
                {
                    leftline[line]=1;
                    rightline[line]=88;
                }

             }




    for(i=0;i<=59;i++){
        zhong[i]=(rightline[i]+leftline[i])/2;
    }
    for(i=0;i<=59;i++){
      piancha[i]=zhong[i]-45;
    }

}

void saoxian_huan()
{
    if(image[58][45]==255){                      //底边中点为白
           for( list=45;list>=1;list--) {
               if(image[58][list]==255&&image[58][list-1]==0)
                                   {
                                       leftline[58]=list;
                                       break;
                                   }
                                 if(list==1)
                                   {
                           leftline[58]=1;
                                   }
           }
           for( list=45;list<=88;list++)
                          {
                             if(image[58][list]==255&&image[58][list+1]==0)
                               {
                                   rightline[58]=list;
                                   break;
                               }
                             if(list==88)
                               {
                                 rightline[58]=88;
                               }
                          }
       }
       else{
           for( list=80;list>=1;list--) {
                    if(image[58][list]==255&&image[58][list-1]==0)
                                        {
                                            leftline[58]=list;
                                            break;
                                        }
                                      if(list==1)
                                        {
                                leftline[58]=1;
                                        }
                }
                for( list=10;list<=88;list++)
                               {
                                  if(image[58][list]==255&&image[58][list+1]==0)
                                    {
                                        rightline[58]=list;
                                        break;
                                    }
                                  if(list==88)
                                    {
                                      rightline[58]=88;
                                    }
                               }
       }
      //////////////////////////////////////////////////////////////////////////////////////

       zhong[58]=(leftline[58]+rightline[58])/2;

       for( line=57;line>=xline-4;line--){
           for( list=zhong[line+1];list>=1;list--) {                    ////////////扫左线
               if(image[line][list]==255&&image[line][list-1]==0)
                                  {
                           leftline[line]=list;
                            break;
                                   }
                           if(list==1)
                             {
                           leftline[line]=1;
                               }
                    }

       for( list=zhong[line+1];list<=88;list++)                            ///////////扫右线
                            {
                               if(image[line][list]==255&&image[line][list+1]==0)
                                 {
                                     rightline[line]=list;
                                     break;
                                 }
                               if(list==88)
                                 {
                                   rightline[line]=88;
                                 }
                            }
       zhong[line]=(leftline[line]+rightline[line])/2;
       pian[line]=zhong[line]-45;
       }
}


void saoxian2()
{
    if(image[58][45]==255){                      //底边中点为白
        for( list=45;list>=1;list--) {
            if(image[58][list]==255&&image[58][list-1]==0)
                                {
                                    leftline[58]=list;
                                    break;
                                }
                              if(list==1)
                                {
                        leftline[58]=1;
                                }
        }
        for( list=45;list<=88;list++)
                       {
                          if(image[58][list]==255&&image[58][list+1]==0)
                            {
                                rightline[58]=list;
                                break;
                            }
                          if(list==88)
                            {
                              rightline[58]=88;
                            }
                       }
    }
    else{
        for( list=80;list>=1;list--) {
                 if(image[58][list]==255&&image[58][list-1]==0)
                                     {
                                         leftline[58]=list;
                                         break;
                                     }
                                   if(list==1)
                                     {
                             leftline[58]=1;
                                     }
             }
             for( list=10;list<=88;list++)
                            {
                               if(image[58][list]==255&&image[58][list+1]==0)
                                 {
                                     rightline[58]=list;
                                     break;
                                 }
                               if(list==88)
                                 {
                                   rightline[58]=88;
                                 }
                            }
    }
   //////////////////////////////////////////////////////////////////////////////////////

    zhong[58]=(leftline[58]+rightline[58])/2;

    for( line=57;line>=15;line--){
        for( list=zhong[line+1];list>=1;list--) {                    ////////////扫左线
            if(image[line][list]==255&&image[line][list-1]==0)
                               {
                        leftline[line]=list;
                         break;
                                }
                        if(list==1)
                          {
                        leftline[line]=-1;
                            }
                 }

    for( list=zhong[line+1];list<=88;list++)                            ///////////扫右线
                         {
                            if(image[line][list]==255&&image[line][list+1]==0)
                              {
                                  rightline[line]=list;
                                  break;
                              }
                            if(list==88)
                              {
                                rightline[line]=90;
                              }
                         }
    zhong[line]=(leftline[line]+rightline[line])/2;
    pian[line]=zhong[line]-45;
    }

}

void piancha_zhong()
{
//    mubiao1=(rightline[30]+leftline[30])/2;
//       mubiao2=(rightline[35]+leftline[35])/2;
//       mubiao3=(rightline[40]+leftline[40])/2;
//       mubiao4=(rightline[45]+leftline[45])/2;
//       mubiao5=(rightline[50]+leftline[50])/2;
//       mubiao6=(rightline[55]+leftline[55])/2;
           mubiao1=zhong[30]-45;
           mubiao2=zhong[35]-45;
           mubiao3=zhong[42]-45;
           mubiao4=zhong[45]-45;
           mubiao5=zhong[50]-45;
           mubiao6=zhong[55]-45;
       actual=45;
       if(yuanhuan==0){
       piancha_z=(float)(4*mubiao3+4*mubiao4+4*mubiao5+2*mubiao6+45*0)/11;
       }
       else {
                  piancha_z=(float)(6*mubiao4+8*mubiao5+2*mubiao6+45*0)/10;
       }
if(yuanhuan==5){
    piancha_z=(float)(2*mubiao4+11*mubiao5+3*mubiao6+45*0)/9;
}
       if(piancha_z>40){
              piancha_z=40;
          }
          if(piancha_z<-40){
                piancha_z=-40;
              }
}

void piancha2()
{
//    piancha_z=0;
//    weight_count=0;
//    for(i=58;i>=25;i--)
//     {
//         piancha_z+=(zhong[i]-45)*Weight[i];
//         weight_count+=Weight[i];
//     }
//     piancha_z=piancha_z/weight_count;
    for(line=58;line>=17;line--){
    zhong[line]=(leftline[line]+rightline[line])/2;
        pian[line]=zhong[line]-45;

        if(yuanhuanr>2&&yuanhuanr<5){
            pian[line]=zhong[line]-45;
        }
        if(yuanhuan>2&&yuanhuan<5){
            pian[line]=zhong[line]-45;
        }

    }

    last_pianchaz=piancha_z;

//    if(Longest_White_Column<(60-Longest_White_Column+3)){
//        xline=60-Longest_White_Column+3;
//        if(xline>55){
//            xline=55;
//        }
//    }else{
//        xline=45;
//    }

//    if((yuanhuan>1&&yuanhuan<5)||(yuanhuanr>1&&yuanhuanr<5))
//    {
//        xline=28;
//    }else{
//        xline=27;
//    }

    if(yuanhuan<2&&yuanhuanr<2){

     if(abs(pian[xline+1])<=2&&image[xline+1][45]==0){
         pian[xline+1]=pian[xline+2];
     }
     if(abs(pian[xline-2])<=2&&image[xline-2][45]==0){
         pian[xline-2]=(pian[xline+1]+pian[xline+2])/2;
     }
     if(abs(pian[xline-1])<=2&&image[xline-1][45]==0){
         pian[xline-1]=(pian[xline+1]+pian[xline+2])/2;
     }
     if(abs(pian[xline])<=2&&image[xline][45]==0){
         pian[xline]=(pian[xline+1]+pian[xline+2])/2;
     }
    }

//    if(yuanhuan<2&&yuanhuanr<2){
//    xline=Longest_White_Column-4;
//    if(xline<41){
//        xline=41;
//    }
//    if(xline>45){
//        xline=45;
//    }
//    }else{
//        xline=45;
//    }
//    pid_init.pid_turn.kp=22+(18-Longest_White_Column)*1.1;
//if(pid_init.pid_turn.kp<22){
//    pid_init.pid_turn.kp=22;
//}
//if(pid_init.pid_turn.kp>29){
//    pid_init.pid_turn.kp=29;
//}

     piancha_z=(pian[xline-2]+pian[xline-1]+pian[xline]+pian[xline+1]+pian[xline+2])/5;
     piany=(pian[xline-4]+pian[xline-3]+pian[xline-2])/3;
//     if(shizi_flag==1){
//         piancha_z=pian[xline];
//
//         if(abs(piancha_z)<7){
//             piancha_z/=1.2;
//         }
//
//         if(piancha_z>=7)
//         {
//         piancha_z=5+(pian[xline]-7)/1.5;
//         }
//         if(piancha_z<=-7)
//         {
//         piancha_z=-5+(pian[xline]+7)/1.5;
//         }
////         if(abs(piancha_z)>=12){
////             piancha_z=pian[xline]/2;
////         }
//     }

     if(yuanhuan==2){
         if(piancha_z>-2){
             piancha_z=-2;
         }
     }

     if(yuanhuanr==2){
         if(piancha_z<2){
             piancha_z=2;
         }
     }

     if(piancha_z>40){
               piancha_z=40;
           }
           if(piancha_z<-40){
                 piancha_z=-40;
               }

          if(start<4)
          {
              if(piancha_z>1){
                  piancha_z=1;
              } else if(piancha_z<-1){
                  piancha_z=-1;
              }
          }


           pian_in=-piancha_z;



}

void max_white()
{

    if(shizi_flag==1){

            for (j =0; j<=89; j++){
                White_Column[j]=0;
            }


            for (j =20; j<=70; j++)
            {
                for (i = 55; i >= 2; i--)
                {
                    if(image[i][j]==0)
                        break;
                    else
                        White_Column[j]++;
                }
            }
            Longest_White_Column_Left=0;
            Longest_White_Column_Right=0;
            for(i=0;i<=89;i++)
                {
                    if (Longest_White_Column_Left< White_Column[i])
                    {
                        Longest_White_Column_Left= White_Column[i];
                        Longest_White_Column_Left_x= i;
                    }
                }
            for(i=89;i>=0;i--)
                {
                    if (Longest_White_Column_Right< White_Column[i])
                    {
                        Longest_White_Column_Right= White_Column[i];
                        Longest_White_Column_Right_x= i;
                    }
                }
            Longest_White_Column_x=(Longest_White_Column_Left_x+Longest_White_Column_Right_x)/2;
            Longest_White_Column=Longest_White_Column_Left;

            long_wid=0;


            for (j =71; j<=87; j++)
            {
                for (i = 55; i >= 2; i--)
                {
                    if(image[i][j]==0)
                        break;
                    else
                        White_Column[j]++;
                }
            }
            for (j =2; j<=19; j++)
            {
                for (i = 55; i >= 2; i--)
                {
                    if(image[i][j]==0)
                        break;
                    else
                        White_Column[j]++;
                }
            }



            for(list=Longest_White_Column_x;list>=(Longest_White_Column_x-15);list--)
            {
                if((White_Column[list]-White_Column[list-1])>=10)
                {
                    break;
                }
                long_wid++;
            }
            for(list=Longest_White_Column_x;list<=(Longest_White_Column_x-15);list++)
            {
                if((White_Column[list]-White_Column[list+1])>=10)
                {
                    break;
                }
                long_wid++;
            }
            if(long_wid<=6){
                long_or=1;

            }

            if(long_or==1)
            {
                if(Longest_White_Column_x<=45)
                {
                    long_or=0;
                    Longest_White_Column_Left=0;
                    Longest_White_Column_Right=0;
                    for(i=46;i<=80;i++)
                        {
                            if (Longest_White_Column_Left< White_Column[i])
                            {
                                Longest_White_Column_Left= White_Column[i];
                                Longest_White_Column_Left_x= i;
                            }
                        }
                    for(i=80;i>=46;i--)
                        {
                            if (Longest_White_Column_Right< White_Column[i])
                            {
                                Longest_White_Column_Right= White_Column[i];
                                Longest_White_Column_Right_x= i;
                            }
                        }
                    Longest_White_Column_x=(Longest_White_Column_Left_x+Longest_White_Column_Right_x)/2;
                    Longest_White_Column=Longest_White_Column_Left;
                }
                if(Longest_White_Column_x>45&&long_or==1)
                {
                    Longest_White_Column_Left=0;
                    Longest_White_Column_Right=0;
                    for(i=10;i<=44;i++)
                        {
                            if (Longest_White_Column_Left< White_Column[i])
                            {
                                Longest_White_Column_Left= White_Column[i];
                                Longest_White_Column_Left_x= i;
                            }
                        }
                    for(i=44;i>=10;i--)
                        {
                            if (Longest_White_Column_Right< White_Column[i])
                            {
                                Longest_White_Column_Right= White_Column[i];
                                Longest_White_Column_Right_x= i;
                            }
                        }
                    Longest_White_Column_x=(Longest_White_Column_Left_x+Longest_White_Column_Right_x)/2;
                    Longest_White_Column=Longest_White_Column_Left;
                }
            }





         //   ips200_draw_line(Longest_White_Column_x*2,0*2,Longest_White_Column_x*2,59*2, RGB565_RED);



    }else{  ////////////////////////////////////////////////////////////////////////////////////////////
                for (j =0; j<=89; j++){
                    White_Column[j]=0;
                }


                for (j =5; j<=85; j++)
                {
                    for (i = 55; i >= 2; i--)
                    {
                        if(image[i][j]==0)
                            break;
                        else
                            White_Column[j]++;
                    }
                }
                Longest_White_Column_Left=0;
                Longest_White_Column_Right=0;
                for(i=0;i<=89;i++)
                    {
                        if (Longest_White_Column_Left< White_Column[i])
                        {
                            Longest_White_Column_Left= White_Column[i];
                            Longest_White_Column_Left_x= i;
                        }
                    }
                for(i=89;i>=0;i--)
                    {
                        if (Longest_White_Column_Right< White_Column[i])
                        {
                            Longest_White_Column_Right= White_Column[i];
                            Longest_White_Column_Right_x= i;
                        }
                    }
                Longest_White_Column_x=(Longest_White_Column_Left_x+Longest_White_Column_Right_x)/2;
                Longest_White_Column=Longest_White_Column_Left;


    }



    }


void buxian_shizi()
{
    shizipandin=0;
    if(shizipandin==0&&yuanhuan==0){
    for(point_shi1=55;point_shi1>=25;point_shi1--)
               {
               m1=rightline[point_shi1+3]-rightline[point_shi1];
               m2=rightline[point_shi1+2]-rightline[point_shi1];
               m3=rightline[point_shi1]-rightline[point_shi1-2];
               m4=rightline[point_shi1]-rightline[point_shi1-1];
                   if(m1>5&&m2>2&&m3<5&&m4<4&&rightline[point_shi1+5]>70&&rightline[point_shi1+6]>70&&image[point_shi1+5][75]==255&&image[point_shi1+6][76]==255)
                   {
                       shizipandin=1;
                       break;
                   }
               }
    }
    if(shizipandin==1&&rightline[50]>84&&leftline[50]>10){
        shizipandin=0;
    }
    if(shizipandin==1){
        for(point_shi2=55;point_shi2>=25;point_shi2--)
                  {
                  n1=leftline[point_shi2]-leftline[point_shi2+3];
                  n2=leftline[point_shi2]-leftline[point_shi2+2];
                  n3=leftline[point_shi2-2]-leftline[point_shi2];
                  n4=leftline[point_shi2-1]-leftline[point_shi2];

                      if(n1>7&&n2>2&&n3<5&&n4<4&&leftline[point_shi2+6]<20&&leftline[point_shi2+7]<20&&image[point_shi1+5][15]==255&&image[point_shi1+6][14]==255)
                      {
                          shizipandin=2;
                          break;
                      }
                    }
                   }
    if(shizipandin==1){
        shizipandin=0;
    }
    if(shizipandin==2){

//        if(rightline[point_shi1]<40){
//            rightline[point_shi1]=40;
//        }
//        if(leftline[point_shi2]>50){
//            leftline[point_shi2]=50;
//           }
    //   gpio_set_level(BUZZER_PIN,GPIO_HIGH);
    buxian(leftline[point_shi2],point_shi2,5,55);
    buxian(rightline[point_shi1],point_shi1,86,55);
    saoxian2();
    }
    else{
   //   gpio_set_level(BUZZER_PIN,GPIO_LOW);
    }

}

void shizi_panduan()
{
    if(yuanhuan==0&&yuanhuanr==0)
    {
        if(leftline[xline-2]<3&&leftline[xline-3]<3&&leftline[xline-4]<3&&
           rightline[xline-2]>85&&rightline[xline-3]>85&&rightline[xline-4]>85)
        {
            shizi_flag=1;
        }
    }else{
        shizi_flag=0;
    }
    if((leftline[xline]>4&&leftline[xline-1]>4)||
       (rightline[xline]<84&&rightline[xline-1]<84))
    {
        shizi_flag=0;
    }

    if(shizi_flag==1){
        for(line=45;line>=20;line--)
        {
            if(leftline[line]>10)
            {
                leftline[xline]=leftline[line];
                break;
            }
        }
        for(line=45;line>=20;line--)
        {
            if(rightline[line]<80)
            {
                rightline[xline]=rightline[line];
                break;
            }
        }
    }
}

void shizi2()
{
    if(yuanhuan<2&&yuanhuanr<2)
    {
        if((leftline[xline-5]<7&&rightline[xline-5]>82&&image[xline-5][45]==255)||
           (leftline[xline]<7&&rightline[xline]>82&&image[xline][45]==255)||
           (leftline[xline+5]<7&&rightline[xline+5]>82&&image[xline+5][45]==255))
        {
            shizi_flag=1;
        }
    }else{
        shizi_flag=0;
    }

    if(leftline[xline+1]>6&&rightline[xline+1]<82){
        shizi_flag=0;
    }

    if(shizi_flag==1){
        yuanhuan=0;
        yuanhuanr=0;
    }


    max_white();

    if(shizi_flag==1){

  //      ips200_draw_line(Longest_White_Column_x*2,0*2,Longest_White_Column_x*2,59*2, RGB565_GREEN);
        for( line=53;line>=13;line--){
            for( list=Longest_White_Column_x;list>=1;list--) {                    ////////////扫左线
                if(image[line][list]==255&&image[line][list-1]==0)
                                   {
                            leftline[line]=list;
                             break;
                                    }
                            if(list==1)
                              {
                            leftline[line]=1;
                                }
                     }

        for( list=Longest_White_Column_x;list<=88;list++)                            ///////////扫右线
                             {
                                if(image[line][list]==255&&image[line][list+1]==0)
                                  {
                                      rightline[line]=list;
                                      break;
                                  }
                                if(list==88)
                                  {
                                    rightline[line]=88;
                                  }
                             }
        }

        for(line=14;line<=52;line++){
            if(leftline[line]-leftline[line+2]>10&&leftline[line+2]<16
               &&image[line][leftline[line]+5]==255){
                buxian(leftline[line],line,5,58);
  //              ips200_draw_line(leftline[line]*2,line*2,5*2,58*2, RGB565_RED);
            break;
            }
        }

        for(line=14;line<52;line++){
            if(rightline[line+2]-rightline[line]>10&&rightline[line+2]>74
               &&image[line][rightline[line]-5]==255){
                buxian(rightline[line],line,85,58);
   //             ips200_draw_line(rightline[line]*2,line*2,85*2,58*2, RGB565_RED);
            break;
            }
        }

        saoxian_huan();

    }



}


void yuanhuanpanduan_zuo2()//圆环判断
{

    if(yuanhuan==0&&yuanhuanr==0&&shizi_flag==0&&start==4)
    {
        for(point_1=48;point_1>=25;point_1--)
        {

            b=leftline[point_1]-leftline[point_1+2];
            c=leftline[point_1-2]-leftline[point_1];
            d=leftline[point_1-4];
            e=leftline[point_1-5];


            if(b>=0&&c<-7&&d<4&&e<4
              &&rightline[point_1-5]<87&&rightline[point_1-6]<86)//&&leftline[point_1-3]<5&&leftline[point_1-4]<5&&leftline[point_1-5]<5&&b1-c1<3&&b1-c1>-3&&c1-d1<3&&c1-d1>-3&&image[point_1][4]==255)
            {
                for(i=leftline[point_1];i>=leftline[point_1]-7;i--){
                    if(image[point_1][i]==255){
                        yuanhuan=1;
                        sum1=0;
                        sum2=0;
                        sum3=0;
                        sumz=0;
                        break;
                    }
                }

            }

            if(yuanhuan==1){
            break;
            }
        }

//        chuqu=0;
//        for(line=48;line>37;line--){
//            if(rightline[line]>86){
//                chuqu++;
//            }
//            if(chuqu>=2){
//                yuanhuan=0;
//            }
//        }
    }

    if(yuanhuan==1){
//        if(rightline[49]>86||rightline[45]>86||rightline[42]>86||rightline[39]>86){
//            yuanhuan=0;
//        }
        chuqu=0;
        for(line=41;line>22;line--){
            if(rightline[line]>85){
                chuqu++;
            }
            if(chuqu>=2){
                yuanhuan=0;
            }
        }

        for(line=41;i>27;i--){
            if((rightline[line-3]-rightline[line])>3){
                yuanhuan=0;
            }
        }



    }

    if(shizi_flag==1&&yuanhuan==1){
        yuanhuan=0;
    }

    if(yuanhuan==1&&sum3>1000&&sum3<14000)
    {
        sumz=0;
    }

    if(yuanhuan==1&&sum3<14000&&Longest_White_Column<46)
   {
       yuanhuan=0;
   }


    if(yuanhuan==1&&sum3>2000&&sum3<4400){
        chuqu=0;
        for(line=53;line>24;line--){
            if(leftline[line]<5){
                chuqu++;
            }
        }
        if(chuqu<3){
            yuanhuan=0;
        }
    }

        if(yuanhuan==1){   //&&sum3<=17000)

            leftline[xline-2]=rightline[xline-2]-kuan;
            leftline[xline-1]=rightline[xline-1]-kuan;
            leftline[xline]=rightline[xline]-kuan;
            leftline[xline+1]=rightline[xline+1]-kuan;
            leftline[xline+2]=rightline[xline+2]-kuan;

        }

           if(yuanhuan==1&&sum3>20000)     ///&&yuanhuan_2==1)
           {

                       yuanhuan=2;
                       yuanhuan2_1=1;
                       yuanz2=19;
                       yuanli=59;
                       last_leftline=0;
                       sum1=0;
                       sum2=0;
                       sum3=0;

           }
           if(yuanhuan==1&&sum3>35000&&yuanhuan2_1!=2)
           {
               yuanhuan=0;
               yuanhuan2_1=0;
           }

           if(yuanhuan==2)
           {
           if(yuanli>71){
                           yuanli=71;
                       }
           }

           if(yuanhuan2_1==1)
             {
               chuqu=0;
               for(line=yuanz2-4;line<57;line++){
                     for(list=yuanli+16;list>2;list--)
                     {
                         if(image[line][list]==0&&image[line][list-1]==0)
                         {
                             break;
                         }
                         if(image[line][list]==255&&image[line][list-1]==0)
                          {
                              leftline[line]=list;
                              break;
                          }
                         if(list==4){
                             chuqu++;
                         }
                     }
                     if(chuqu>4){
                         chuqu=0;
                         break;
                     }
                  }

               for(line=yuanz2-4;line<57;line++){
                     if(leftline[line]-leftline[line+1]>11&&leftline[line-2]-leftline[line]>=0&&
                             leftline[line+1]<4&&leftline[line]<87&&leftline[line]>15){

                         yuanhuan2_1=2;
                         yuanz2=line;
                         yuanli=leftline[line];

                         break;
                     }
             }

             }

               if(yuanhuan2_1==2){
                   chuqu=0;
                   for(line=yuanz2-4;line<57;line++){
                         for(list=yuanli+16;list>2;list--)
                         {
                             if(image[line][list]==0&&image[line][list-1]==0)
                             {
                                 break;
                             }
                             if(image[line][list]==255&&image[line][list-1]==0)
                              {
                                  leftline[line]=list;
                                  break;
                              }
                             if(list==4){
                                 chuqu++;
                             }
                         }
                         if(chuqu>4){
                             chuqu=0;
                             break;
                         }
                      }

                   for(line=yuanz2-4;line<57;line++){
                       if(line==55){
                           break;
                       }
                         if(leftline[line]-leftline[line+1]>11&&leftline[line-2]-leftline[line]>=0&&
                                 leftline[line+1]<4&&leftline[line]<87&&leftline[line]>15){

                             yuanhuan2_1=2;
                             yuanz2=line;
                             yuanli=leftline[line];
                             buxian(leftline[yuanz2],yuanz2,81,58);
          //                   ips200_draw_line(leftline[yuanz2]*2,yuanz2*2,84*2,58*2, RGB565_RED);
                             saoxian_huan();

                             last_leftline=leftline[yuanz2];
                             last_yuanz2=yuanz2;
                             break;
                         }else if(line==54&&last_leftline!=0&&leftline[line]<87&&leftline[line]>15)
                         {
                             buxian(last_leftline,last_yuanz2,81,58);
          //                   ips200_draw_line(last_leftline*2,last_yuanz2*2,84*2,58*2, RGB565_RED);
                             saoxian_huan();
                             break;
                         }
               }
               }

          if(yuanhuan==2&&sumz>1800)
          {
              yuanhuan2_1=0;
              yuanhuan=3;
              sum1=0;
              sum2=0;
              sum3=0;
          }
//          if(yuanhuan==4)
//          {
//              saoxian2();
//          }
          if(yuanhuan==3&&sum3>7000){
              yuanhuan=4;
          }


          if(yuanhuan==4)
          {
              for(line=58;line>23;line--)
              {
                  if(rightline[line-3]-rightline[line]>5&&rightline[line]>30
                   &&image[line-2][rightline[line]]==255&&image[line+2][rightline[line]]==255)
                  {
                      yuanhuan=5;
                      break;
                  }
              }
          }
          if(yuanhuan==5)
            {
              buxian(46,20,87,58);
                saoxian_huan();
       //         ips200_draw_line(45*2,20*2,85*2,58*2,RGB565_RED);

            }
          if(yuanhuan==5&&sumz>16000)//||(yuanhuan==4&&sumz>20400))
          {
              yuanhuan=6;
              sum1=0;
              sum2=0;
              sum3=0;

          }


          if(yuanhuan==6)
          {
              leftline[xline-2]=rightline[xline-2]-kuan;
              leftline[xline-1]=rightline[xline-1]-kuan;
              leftline[xline]=rightline[xline]-kuan;
              leftline[xline+1]=rightline[xline+1]-kuan;
              leftline[xline+2]=rightline[xline+2]-kuan;
          }

          if(yuanhuan==6&&sum3>=23500&&leftline[30]>20&&leftline[40]>2&&leftline[45]>2)
          {
              yuanhuan=0;
              chong=1;
          }



//          if(yuanhuan!=0||shizipandin==2){
//              gpio_set_level(BUZZER_PIN,GPIO_HIGH);
//          } else{
//              gpio_set_level(BUZZER_PIN,GPIO_LOW);
//          }

}

void yuanhuanpanduan_you()//圆环判断
{

    if(yuanhuanr==0&&yuanhuan==0&&shizi_flag==0&&start==4)
    {
        for(point_1=48;point_1>=25;point_1--)
        {

            b=rightline[point_1]-rightline[point_1+2];
            c=rightline[point_1-2]-rightline[point_1];
            d=rightline[point_1-4];
            e=rightline[point_1-5];


            if(b<=0&&c>9&&d>84&&e>84
              &&leftline[point_1-3]>2&&leftline[point_1-5]>3)//&&leftline[point_1-3]<5&&leftline[point_1-4]<5&&leftline[point_1-5]<5&&b1-c1<3&&b1-c1>-3&&c1-d1<3&&c1-d1>-3&&image[point_1][4]==255)
            {
                for(i=rightline[point_1];i<=rightline[point_1]+8;i++){
                    if(image[point_1][i]==255){
                        yuanhuanr=1;
                        sum1=0;
                        sum2=0;
                        sum3=0;
                        sumz=0;
                        break;
                    }
                }
            }
            if(yuanhuanr==1){
            break;
            }
        }

//        for(line=48;line>=37;line--){
//            if(leftline[line]<5){
//                yuanhuanr=0;
//                break;
//            }
//        }

    }

    if(yuanhuanr==1){
//        if(leftline[45]<3||leftline[42]<3){
//            yuanhuanr=0;
//        }
                chuqu=0;
        for(line=42;line>22;line--){
            if(leftline[line]<5){
                chuqu++;
            }
            if(chuqu>=2){
                yuanhuanr=0;
            }
        }

        for(line=36;i>27;i--){
            if((leftline[line]-leftline[line-3])>3){
                yuanhuanr=0;
            }
        }


    }

    if(shizi_flag==1&&yuanhuanr==1){
        yuanhuanr=0;
    }

    if(yuanhuanr==1&&sum3>1000&&sum3<14000)
    {
        sumz=0;
    }

    if(yuanhuanr==1&&sum3<14000&&Longest_White_Column<46)
   {
       yuanhuanr=0;
   }

    if(yuanhuanr==1&&sum3>2000&&sum3<4400){
        chuqu=0;
        for(line=52;line>24;line--){
            if(rightline[line]>84){
                chuqu++;
            }
        }
        if(chuqu<3){
            yuanhuanr=0;
        }
    }


        if(yuanhuanr==1){   //&&sum3<=17000)

            rightline[xline-2]=leftline[xline-2]+kuan;
            rightline[xline-1]=leftline[xline-1]+kuan;
            rightline[xline]=leftline[xline]+kuan;
            rightline[xline+1]=leftline[xline+1]+kuan;
            rightline[xline+2]=leftline[xline+2]+kuan;

        }

           if(yuanhuanr==1&&sum3>20000)     ///&&yuanhuan_2==1)
           {
                       yuanhuanr=2;
                       yuanhuanr2_1=1;
                       yuanz2=19;
                       yuanli=59;
                       last_rightline=0;
                       sum1=0;
                       sum2=0;
                       sum3=0;


           }
           if(yuanhuanr==1&&sum3>35000&&yuanhuanr2_1!=2)
           {
               yuanhuanr=0;
               yuanhuanr2_1=0;
           }

           if(yuanhuanr==2)
             {

               if(yuanli<19){
                   yuanli=19;
               }
             }

           if(yuanhuanr2_1==1)
           {
               chuqu=0;
               for(line=yuanz2-4;line<57;line++){
                   for(list=yuanli-16;list<88;list++){
                       if(image[line][list]==0&&image[line][list+1]==0){
                           break;
                       }
                       if(image[line][list]==255&&image[line][list+1]==0)
                       {
                           rightline[line]=list;
                           break;
                       }
                       if(list==86){
                           chuqu++;
                       }
                   }
                   if(chuqu>4){
                       chuqu=0;
                       break;
                   }
               }

               for(line=yuanz2-4;line<57;line++){
                   if(rightline[line+1]-rightline[line]>11&&rightline[line]-rightline[line-2]>=0
                      &&rightline[line+1]>84&&rightline[line]>3&&rightline[line]<76)
                   {
                       yuanhuanr2_1=2;
                       yuanz2=line;
                       yuanli=rightline[line];
                       break;
                   }
               }

           }

           if(yuanhuanr2_1==2){
               chuqu=0;
               for(line=yuanz2-4;line<57;line++){
                   for(list=yuanli-16;list<88;list++){
                       if(image[line][list]==0&&image[line][list+1]==0){
                           break;
                       }
                       if(image[line][list]==255&&image[line][list+1]==0)
                       {
                           rightline[line]=list;
                           break;
                       }
                       if(list==86){
                           chuqu++;
                       }
                   }
                   if(chuqu>4){
                       chuqu=0;
                       break;
                   }
               }

               for(line=yuanz2-4;line<57;line++){
                   if(line==55){
                       break;
                   }
                   if(rightline[line+1]-rightline[line]>11&&rightline[line]-rightline[line-2]>=0
                      &&rightline[line+1]>84&&rightline[line]>3&&rightline[line]<76)
                   {
                       yuanhuanr2_1=2;
                       yuanz2=line;
                       yuanli=rightline[line];
                       buxian(rightline[yuanz2],yuanz2,6,58);
        //               ips200_draw_line(rightline[yuanz2]*2,yuanz2*2,10*2,58*2,RGB565_RED);
                       saoxian_huan();

                       last_rightline=rightline[yuanz2];
                       last_yuanz2=yuanz2;
                       break;
                   }else if(line==54&&last_rightline!=0&&rightline[line]>3&&rightline[line]<76){
                       buxian(last_rightline,last_yuanz2,8,58);
      //                 ips200_draw_line(last_rightline*2,last_yuanz2*2,10*2,58*2,RGB565_RED);
                       saoxian_huan();
                       break;
                   }
               }
           }

           if(yuanhuanr==2&&sumz<-1800){
               yuanhuanr2_1=0;
               yuanhuanr=3;
               sum1=0;
               sum2=0;
               sum3=0;
           }



          if(yuanhuanr==3&&sum3>7000){
              yuanhuanr=4;
          }



          if(yuanhuanr==4)
          {
              for(line=50;line>23;line--)
              {
                  if(leftline[line]-leftline[line-3]>5
                   &&leftline[line]<68&&image[line-2][leftline[line]]==255
                   &&image[line+2][leftline[line]]==255)
                  {
                      yuanhuanr=5;
                      break;
                  }
              }
          }
          if(yuanhuanr==5)
            {
              buxian(44,20,2,58);
              saoxian_huan();
    //          ips200_draw_line(44*2,20*2,5*2,58*2,RGB565_RED);
            }
          if(yuanhuanr==5&&sumz<-16300)
          {
              yuanhuanr=6;
              sum1=0;
              sum2=0;
              sum3=0;

          }
          if(yuanhuanr==6)
          {
              rightline[xline-2]=leftline[xline-2]+kuan;
              rightline[xline-1]=leftline[xline-1]+kuan;
              rightline[xline]=leftline[xline]+kuan;
              rightline[xline+1]=leftline[xline+1]+kuan;
              rightline[xline+2]=leftline[xline+2]+kuan;
          }
          if(yuanhuanr==6&&sum3>=23500&&rightline[30]<77&&rightline[40]<87&&rightline[45]<87)
          {
              yuanhuanr=0;
          }



//          if(yuanhuan!=0||shizipandin==2){
//              gpio_set_level(BUZZER_PIN,GPIO_HIGH);
//          } else{
//              gpio_set_level(BUZZER_PIN,GPIO_LOW);
//          }

//          if(yuanhuan!=0||yuanhuanr!=0){
//                            gpio_set_level(BUZZER_PIN,GPIO_HIGH);
//                        } else{
//                            gpio_set_level(BUZZER_PIN,GPIO_LOW);
//                        }

//          if((yuanhuan!=0||yuanhuanr!=0||shizi_flag==1)&&start>0){
//                            gpio_set_level(BUZZER_PIN,GPIO_HIGH);
//                        } else{
//                            gpio_set_level(BUZZER_PIN,GPIO_LOW);
//                        }
          if((yuanhuan!=0||yuanhuanr!=0||shizi_flag==1)&&start>0){
                        //    gpio_set_level(BUZZER_PIN,GPIO_HIGH);
              pwm_init(ATOM3_CH0_P33_10,1500,1500);
                        } else{
                       //     gpio_set_level(BUZZER_PIN,GPIO_LOW);
                            pwm_init(ATOM3_CH0_P33_10,1500,0);
                        }
}

void tingche(){
    count_ting=0;
    if(ting_flag==0&&start==4){
    for(list=10;list<=70;list++){

    if(image[50][list]==255&&image[50][list+1]==0)
            {
        count_ting++;
    }
    if(count_ting>=6){
        ting_flag=1;
           sum1=0;
           sum2=0;
           sum3=0;
        }
    }
}

    count_ting=0;
    if(ting_flag==0&&start==4){
    for(list=10;list<=70;list++){

    if(image[45][list]==255&&image[45][list+1]==0)
            {
        count_ting++;
    }
    if(count_ting>=6){
        ting_flag=1;
           sum1=0;
           sum2=0;
           sum3=0;
        }
    }
}

    if(ting_flag==1&&sum3>22000){

        ting_flag=2;
        }

}

void baohu(){
    count_bao=0;
    for(i=1;i<88;i++){
        if(image[57][i]==0){
            count_bao++;
        }
        if(image[56][i]==0){
            count_bao++;
        }
    }

    if(count_bao>172){
        baohupandin=1;
    }
//    else{
//        baohupandin=0;
//    }
}



//===================================================显  示===================================================
void IPS_show(void)
{
    ips200_show_gray_image(0, 0, (const uint8 *)mt9v03x_image, MT9V03X_W, MT9V03X_H, 188, 120, Threshold);
    ips200_show_string(0,130,"piancha_z:");          ips200_show_int (90,130,piancha_z,3);
    ips200_show_string(0,130+16*1,"left[30]:");      ips200_show_int (90,130+16*1,leftline[33],3);
    ips200_show_string(0,130+16*2,"right[30]:");     ips200_show_int (90,130+16*2,rightline[33],3);
    ips200_show_string(0,130+16*3,"zhong[30]:");     ips200_show_int (90,130+16*3,zhong[33],3);
    ips200_show_string(0,130+16*4,"Threshold:");     ips200_show_int (90,130+16*4,Threshold,3);
    ips200_show_string(0,130+16*5,"yuanhuan:");      ips200_show_int (90,130+16*5,yuanhuan,2);
    ips200_show_string(0,130+16*6,"yuanhuanr:");     ips200_show_int (90,130+16*6,yuanhuanr,2);
    ips200_show_string(0,130+16*7,"sum3:");          ips200_show_int (90,130+16*7,sum3,6);
    ips200_show_string(0,130+16*8,"sumz:");          ips200_show_int (90,130+16*8,sumz,6);
//    ips200_show_string(0,130+16*9,"time");           ips200_show_int (90,130+16*9,image_process_time/10000,3);
    ips200_show_string(0,130+16*9,"kp");             ips200_show_float (90,130+16*9,pid_init.pid_turn.kp,3,3);
    ips200_show_string(0,130+16*10,"kd");            ips200_show_float (90,130+16*10,pid_init.pid_turn.kd,3,3);

    ips200_show_int (150,130,speed_target_l,3);
    ips200_show_int (150,130+16*1,speed_target_r,3);
    ips200_show_int (150,130+16*2,Longest_White_Column_x,3);
    ips200_show_int (150,130+16*3,Longest_White_Column,3);
    ips200_show_int (150,130+16*4,shizi_flag,3);
    ips200_show_int (150,130+16*5,xline,8);
    ips200_show_int (150,130+16*6,start,8);
    ips200_show_int (150,130+16*7,baohupandin,8);

}

void IPS_show2(void)
{
    ips200_show_string(16,16*0,"ave_speed");      ips200_show_int (110,16*0,ave_speed,3);
    ips200_show_string(16,16*1,"turn.kp");      ips200_show_float(110,16*1,pid_init.pid_turn.kp,2,2);
    ips200_show_string(16,16*2,"turn.kd");      ips200_show_float(110,16*2,pid_init.pid_turn.kd,2,2);
    ips200_show_string(16,16*3,"yaw.kp");      ips200_show_float(110,16*3,pid_init.pid_yaw_speed.kp,2,3);
    ips200_show_string(16,16*4,"yaw.kd");      ips200_show_float(110,16*4,pid_init.pid_yaw_speed.kd,2,3);
    ips200_show_string(16,16*5,"speedl.kp");      ips200_show_float(110,16*5,pid_init.pid_speedl.kp,2,3);
    ips200_show_string(16,16*6,"speedl.ki");      ips200_show_float(110,16*6,pid_init.pid_speedl.ki,2,3);
    ips200_show_string(16,16*7,"speedr.kp");      ips200_show_float(110,16*7,pid_init.pid_speedr.kp,2,3);
    ips200_show_string(16,16*8,"speedr.ki");      ips200_show_float(110,16*8,pid_init.pid_speedr.ki,2,3);
    ips200_show_string(16,16*9,"xline");      ips200_show_float(110,16*9,xline,2,3);
    ips200_show_string(16,16*10,"dajin_a");      ips200_show_float(110,16*10,dajin_a,2,3);
    ips200_show_string(16,16*11,"fuya");      ips200_show_float(110,16*11,fuya_max,4,1);
    ips200_show_string(16,16*12,"jiasu");      ips200_show_float(110,16*12,jiasu_xishu,4,1);


}
//===================================================元素识别===================================================


//===================================================图像处理===================================================

void image_process(void)
{


        if(mt9v03x_finish_flag){
            system_start ();
            dajinfa();
            Get_Use_Image();
                    erzhihua();
      //              max_white();
     //               Bin_Image_Filter();

//                    if(shizi_flag==1){
//                        saoxian();
//                    }else{
                    saoxian2();
               //     }

                    tingche();
                    baohu();


                    shizi2();

       //             shizi_panduan();
                yuanhuanpanduan_zuo2();
                yuanhuanpanduan_you();

 //               ips200_draw_line(0*2,22*2,89*2,22*2, RGB565_RED);
//                ips200_draw_line(0*2,47*2,89*2,47*2, RGB565_RED);


                    piancha2();


            image_process_time=system_getval ();
            mt9v03x_finish_flag=0;
           }

}


