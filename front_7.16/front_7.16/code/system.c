#include "system.h"
#define SERVO_MOTOR_FREQ            (300)

void all_init(void)
{
    system_delay_init();//系统延时函数初始化
//    SPI_WIFI_Init();
    motor_init(); //电机初始化
    ips200_init(IPS200_TYPE_SPI);//屏幕初始化
    wireless_uart_init();

    encoder_init();//编码器初始化
    imu660ra_init();//陀螺仪初始化
    mt9v03x_init();
//    gpio_init(BUZZER_PIN, GPO, GPIO_LOW, GPO_PUSH_PULL);//蜂鸣器初始化
//    pwm_init(ATOM2_CH0_P33_10, 10000, 0);
    button_init();//按键初始化
    pwm_init(ATOM3_CH0_P33_10,1500,0);

    PID_init();
    pwm_init(SERVO_MOTOR_PWM, SERVO_MOTOR_FREQ, 9900);
    Brushless_Init();
//    seekfree_Init();
//    read_flash();//flash初始化
    time_init();//定时器初始化
}

//电机初始化
void motor_init(void)
{
//    pwm_init(ATOM0_CH4_P02_4, 17000, 0);
//    pwm_init(ATOM0_CH5_P02_5, 17000, 0);
//    pwm_init(ATOM0_CH6_P02_6, 17000, 0);
//    pwm_init(ATOM0_CH7_P02_7, 17000, 0);
    gpio_init(DIR_R1, GPO, GPIO_HIGH, GPO_PUSH_PULL);        // GPIO 初始化为输出 默认上拉输出高
    pwm_init(PWM_R1, 17000, 0);                              // PWM 通道初始化频率 17KHz 占空比初始为 0
    gpio_init(DIR_L1, GPO, GPIO_HIGH, GPO_PUSH_PULL);        // GPIO 初始化为输出 默认上拉输出高
    pwm_init(PWM_L1, 17000, 0);                              // PWM 通道初始化频率 17KHz 占空比初始为 0
}


//编码器初始化函数
void encoder_init(void)
{
    encoder_dir_init(ENCODER_L,ENCODER_L_A,ENCODER_L_B);
    encoder_dir_init(ENCODER_R,ENCODER_R_A,ENCODER_R_B);
}


//定时器初始化函数
void time_init(void)
{
    pit_ms_init(CCU60_CH0,2); //1ms周期中断
    pit_ms_init(CCU60_CH1,2); //5ms
    //pit_ms_init(CCU61_CH0,5); //5ms
}

//蜂鸣器初始化
void buzzer_init(void)
{
    gpio_init(BUZZER_PIN, GPO, GPIO_LOW, GPO_PUSH_PULL);
}

//按键初始化
void button_init(void)
{
    gpio_init(KEY1, GPI, GPIO_HIGH, GPI_PULL_UP);           // 初始化 KEY1 输入 默认高电平 上拉输入
    gpio_init(KEY2, GPI, GPIO_HIGH, GPI_PULL_UP);           // 初始化 KEY2 输入 默认高电平 上拉输入
    gpio_init(KEY3, GPI, GPIO_HIGH, GPI_PULL_UP);           // 初始化 KEY3 输入 默认高电平 上拉输入
    gpio_init(KEY4, GPI, GPIO_HIGH, GPI_PULL_UP);           // 初始化 KEY4 输入 默认高电平 上拉输入
    gpio_init(KEY5, GPI, GPIO_HIGH, GPI_PULL_UP);           // 初始化 KEY4 输入 默认高电平 上拉输入
    gpio_init(SWITCH1, GPI, GPIO_HIGH, GPI_PULL_UP);        // 初始化 SWITCH1 输入 默认高电平 上拉输入
    gpio_init(SWITCH2, GPI, GPIO_HIGH, GPI_PULL_UP);        // 初始化 SWITCH2 输入 默认高电平 上拉输入
}

void Brushless_Init(void)
{
    pwm_init(Bruless_L, 300, 0);                                                   // PWM 通道1 初始化频率50Hz  占空比初始为 0
    pwm_init(Bruless_R, 300, 0);                                                   // PWM 通道2 初始化频率50Hz  占空比初始为 0
}


