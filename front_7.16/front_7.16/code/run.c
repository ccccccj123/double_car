#include "run.h"

float turn_output;
int Tduty;
int speed_dutyl, speed_dutyr;
int mid_error;
int start20ms;
int turn8ms = 0;
int jiao4ms = 0;
int speed2ms = 0;
int imu6 = 0;
int speed_target = 0, speed_target_r, speed_target_l;
int t = 0;
int stop_flag = 0;
uint8 Start_Drive = 0;

#define realSpeedfactor 1.759

static void update_turn_loop(void);
static void update_yaw_loop(void);
static void stop_motor_targets(void);
static uint8 is_straight_accel_candidate(void);
static void update_straight_accel_target(void);
static void update_turning_target(void);
static void update_speed_targets(void);
static void update_speed_pwm(void);
static void apply_motor_pwm(void);

static void update_turn_loop(void)
{
    turn8ms++;
    if(turn8ms % 4 == 0)
    {
        turn_output = PID_turn((float)pian_in);
        turn8ms = 0;
    }
}

static void update_yaw_loop(void)
{
    jiao4ms++;
    if(jiao4ms % 2 == 0)
    {
        Tduty = PID_yaw_Speed((float)imu660ra.gz, (float)turn_output);
        jiao4ms = 0;
    }
}

static void stop_motor_targets(void)
{
    speed_target_r = 0;
    speed_target_l = 0;
    pwm_set_duty(SERVO_MOTOR_PWM, 300);
}

static uint8 is_straight_accel_candidate(void)
{
    return (abs(pian_in) < 3 &&
            abs(piany) < 4 &&
            abs(Longest_White_Column_x - 45) <= 15 &&
            encoder.left > 130 &&
            encoder.right > 130 &&
            yuanhuan == 0 &&
            yuanhuanr == 0 &&
            Longest_White_Column > 44);
}

static void update_straight_accel_target(void)
{
    for(i = 48; i >= 22; i--)
    {
        if(leftline[i] - leftline[i - 1] > 10)
        {
            break;
        }
        if(rightline[i - 1] - rightline[i] > 10)
        {
            break;
        }
        if(i == 22)
        {
            zhidao_flag = 1;
        }
    }

    if(zhidao_flag == 1)
    {
        speed_target_r = ave_speed + (Longest_White_Column - 44) * jiasu_xishu + Tduty;
        speed_target_l = ave_speed + (Longest_White_Column - 44) * jiasu_xishu - Tduty;
    }
}

static void update_turning_target(void)
{
    zhidao_flag = 0;

    if(Tduty >= 0)
    {
        speed_target_r = ave_speed + 0.8 * Tduty;
        speed_target_l = ave_speed - 1.6 * Tduty;
    }
    else
    {
        speed_target_r = ave_speed + 1.6 * Tduty;
        speed_target_l = ave_speed - 0.8 * Tduty;
    }

    pwm_set_duty(SERVO_MOTOR_PWM, 9900);

    if((yuanhuan > 1 && yuanhuan < 6) || (yuanhuanr > 1 && yuanhuanr < 6))
    {
        if(Tduty >= 0)
        {
            speed_target_r = ave_speed + 25 + 0.8 * Tduty;
            speed_target_l = ave_speed + 25 - 1.6 * Tduty;
        }
        else
        {
            speed_target_r = ave_speed + 25 + 1.6 * Tduty;
            speed_target_l = ave_speed + 25 - 0.8 * Tduty;
        }
        pwm_set_duty(ATOM1_CH1_P33_9, 9900);
    }
}

static void update_speed_targets(void)
{
    if(baohupandin == 1)
    {
        stop_motor_targets();
    }
    else
    {
        if(is_straight_accel_candidate())
        {
            update_straight_accel_target();
        }
        else
        {
            update_turning_target();
        }
    }

    if(ting_flag == 2)
    {
        stop_motor_targets();
    }
}

static void update_speed_pwm(void)
{
    speed_dutyr = (int)PID_Speedr((float)encoder.right, (float)speed_target_r);
    speed_dutyl = (int)PID_Speedl((float)encoder.left, (float)speed_target_l);
}

static void apply_motor_pwm(void)
{
    if(speed_dutyr >= 0)
    {
        gpio_set_level(DIR_R1, GPIO_LOW);
        pwm_set_duty(PWM_R1, speed_dutyr);
    }
    else
    {
        gpio_set_level(DIR_R1, GPIO_HIGH);
        pwm_set_duty(PWM_R1, -speed_dutyr);
    }

    if(speed_dutyl >= 0)
    {
        gpio_set_level(DIR_L1, GPIO_HIGH);
        pwm_set_duty(PWM_L1, speed_dutyl);
    }
    else
    {
        gpio_set_level(DIR_L1, GPIO_LOW);
        pwm_set_duty(PWM_L1, -speed_dutyl);
    }
}

void CH1_LOOP(void)
{
    if(Start_Drive == 2)
    {
        update_turn_loop();
        update_yaw_loop();

        speed2ms++;
        if(speed2ms % 1 == 0)
        {
            update_speed_targets();
            update_speed_pwm();
            speed2ms = 0;
        }

        apply_motor_pwm();
    }
}

void test(void)
{
    if(Start_Drive == 2)
    {
        jiao4ms++;
        if(jiao4ms % 2 == 0)
        {
            t++;
            speed_target = 400 + 300 * sin(2 * 3.1415926 * t / 180);
            jiao4ms = 0;
        }

        speed2ms++;
        if(speed2ms % 1 == 0)
        {
            speed_dutyl = (int)PID_Speedl((float)encoder.left, (float)0);
            speed_dutyr = (int)PID_Speedr((float)encoder.right, (float)speed_target);
            speed2ms = 0;
        }

        apply_motor_pwm();
    }
}
