#include <xc.h>
#include "clcd.h"
#include "keypad.h"
#include "timers.h"

#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = ON
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#define BLOCK        0xFF
#define POWER_STR    "POWER = 900W"
#define PREHEAT_SEC  180       
#define MAX_TEMP     250

#define BUZZER       RC1
#define FAN          RC2
#define HEATER       RC5

#define MENU_SCREEN  0
#define RUN_SCREEN   1

unsigned char minutes = 0;
unsigned char seconds = 0;
unsigned char screen  = MENU_SCREEN;
unsigned char running = 0;

/*---------------------- Helpers ----------------------*/

static void print_2digit(unsigned char value, unsigned char addr)
{
    clcd_putch(value / 10 + '0', addr);
    clcd_putch(value % 10 + '0', addr + 1);
}

static void print_3digit(unsigned int value, unsigned char addr)
{
    clcd_putch(value / 100 + '0', addr);
    clcd_putch((value / 10) % 10 + '0', addr + 1);
    clcd_putch(value % 10 + '0', addr + 2);
}

static void draw_block_row(unsigned char line)
{
    for (unsigned char i = 0; i < 16; i++)
        clcd_putch(BLOCK, line + i);
}

static void show_menu(void)
{
    screen = MENU_SCREEN;
    clcd_clear();
    clcd_print("1.Micro",      LINE1(0));
    clcd_print("2.Grill",      LINE2(0));
    clcd_print("3.Convection", LINE3(0));
    clcd_print("4.Start",      LINE4(0));
}

static void show_time(void)
{
    print_2digit(minutes, LINE1(7));
    print_2digit(seconds, LINE1(10));
}

/*---------------------- Cooking ----------------------*/

static void start_cooking(unsigned char use_heater)
{
    screen = RUN_SCREEN;
    clcd_clear();
    clcd_print("TIME = 00:00",   LINE1(0));
    clcd_print("4.Start/Resume", LINE2(0));
    clcd_print("5.Pause",        LINE3(0));
    clcd_print("6.Stop",         LINE4(0));
    show_time();

    running = 1;
    FAN = 1;
    HEATER = use_heater;
    start_timer();
}

static void stop_cooking(void)
{
    stop_timer();
    running = 0;
    FAN = 0;
    HEATER = 0;
}

static void count_down(void)
{
    if (seconds > 0)
    {
        seconds--;
    }
    else if (minutes > 0)
    {
        minutes--;
        seconds = 59;
    }
    show_time();

    if (minutes == 0 && seconds == 0)
    {
        stop_cooking();
        clcd_clear();
        clcd_print("    TIME UP!", LINE2(0));
        BUZZER = 1;
        __delay_ms(2000);
        BUZZER = 0;
        show_menu();
    }
}

static void add_30_sec(void)
{
    unsigned int total = minutes * 60U + seconds + 30;

    if (total > 5999)              
        total = 5999;

    minutes = total / 60;
    seconds = total % 60;
    show_time();
}

/*---------------------- Input screens ----------------------*/

static void SET_TIME(void)
{
    unsigned int value = 0;

    clcd_clear();
    clcd_print("SET TIME (MM:SS)", LINE1(0));
    clcd_print("TIME- 00:00",      LINE2(0));
    clcd_print("*:CLEAR  #:ENTER", LINE4(0));

    while (1)
    {
        unsigned char k = read_key(STATE);

        if (k >= '0' && k <= '9')
            value = (value % 1000) * 10 + (k - '0');
        else if (k == '*')
            value = 0;
        else if (k == '#' && value != 0)
            break;
        else
            continue;

        print_2digit(value / 100, LINE2(6));
        print_2digit(value % 100, LINE2(9));
    }

    minutes = value / 100;
    seconds = value % 100;
    if (seconds > 59)
        seconds = 59;
}

static unsigned int SET_TEMP(void)
{
    unsigned int value = 0;

    clcd_clear();
    clcd_print("SET TEMP. (\xDF" "C)", LINE1(0));
    clcd_print("TEMP : 000",           LINE2(0));
    clcd_print("*:CLEAR  #:ENTER",     LINE4(0));

    while (1)
    {
        unsigned char k = read_key(STATE);

        if (k >= '0' && k <= '9')
            value = (value % 100) * 10 + (k - '0');
        else if (k == '*')
            value = 0;
        else if (k == '#' && value != 0)
            break;
        else
            continue;

        print_3digit(value, LINE2(7));
    }

    if (value > MAX_TEMP)
        value = MAX_TEMP;
    return value;
}

static void pre_heat(void)
{
    unsigned int remaining = PREHEAT_SEC;

    clcd_clear();
    clcd_print("Pre-Heating",      LINE1(2));
    clcd_print("Time Rem.=000sec", LINE2(0));
    print_3digit(remaining, LINE2(10));

    FAN = 1;
    HEATER = 1;
    start_timer();

    while (remaining > 0)
    {
        if (one_sec_flag)
        {
            one_sec_flag = 0;
            remaining--;
            print_3digit(remaining, LINE2(10));
        }
    }

    stop_timer();
    HEATER = 0;
    FAN = 0;

    BUZZER = 1;
    __delay_ms(500);
    BUZZER = 0;
}

/*------------------------ Main ------------------------*/

void main(void)
{
    ADCON1 = 0x06;                  
    TRISC1 = 0;
    TRISC2 = 0;
    TRISC5 = 0;
    BUZZER = 0;
    FAN = 0;
    HEATER = 0;

    init_clcd();
    init_matrix();
    init_timer2();

    draw_block_row(LINE1(0));
    clcd_print("  Powering ON",   LINE2(0));
    clcd_print(" Microwave Oven", LINE3(0));
    draw_block_row(LINE4(0));
    __delay_ms(2000);

    show_menu();

    while (1)
    {
        unsigned char key = read_key(STATE);

        if (screen == MENU_SCREEN)
        {
            if (key == '1')                 
            {
                clcd_clear();
                clcd_print(POWER_STR, LINE2(0));
                __delay_ms(3000);
                SET_TIME();
                start_cooking(0);
            }
            else if (key == '2')            
            {
                SET_TIME();
                start_cooking(1);
            }
            else if (key == '3')            
            {
                SET_TEMP();
                pre_heat();
                SET_TIME();
                start_cooking(1);
            }
            else if (key == '4')            
            {
                minutes = 0;
                seconds = 30;
                start_cooking(0);
            }
        }
        else if (screen == RUN_SCREEN)
        {
            if (key == '4')
            {
                if (running)
                {
                    add_30_sec();
                }
                else
                {
                    running = 1;
                    FAN = 1;
                    resume_timer();
                }
            }
            else if (key == '5')            
            {
                stop_cooking();
            }
            else if (key == '6')            
            {
                stop_cooking();
                show_menu();
            }

            if (running && one_sec_flag)
            {
                one_sec_flag = 0;
                count_down();
            }
        }
    }
}