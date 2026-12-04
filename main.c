#include "clcd.h"
#include "keypad.h"
#include "timers.h"
#include <xc.h>

#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = ON
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#define BLOCK 0xFF
#define POWER_STR "POWER = 900W"

#define BUZZWER RC1
#define FAN RC2

#define MENU_SCREEN 0
#define RUN_SCREEN 1
#define TEMP_SCREEEN 2

unsigned char minutes = 0;
unsigned char seconds = 0;
unsigned char screen = MENU_SCREEN;
unsigned char running = 0;

volatile unsigned int ms_count = 0;
volatile unsigned char one_sec_flag = 0;

/*-----------------------TIMER2----------------------*/
void __interrupt() isr(void) {
  if (TMR2IF) {
    TMR2IF = 0;
    if (++ms_count >= 1000) {
      ms_count = 0;
      one_sec_flag = 1;
    }
  }
}

void init_timer2(void);

/*-----------------------Screens---------------------*/

static void draw_block_row(unsigned char line) {
  for (unsigned char i = 0; i < 16; i++) {
    clcd_putch(BLOCK, line + i);
  }
}

static void show_menu(void) {

  screen = MENU_SCREEN;
  clcd_clear();
  clcd_print("1.Micro", LINE1(0));
  clcd_print("2.Grill", LINE2(0));
  clcd_print("3.Convection", LINE3(0));
  clcd_print("4.Start", LINE4(0));
}

static void print_2digit(unsigned char value, unsigned char addr) {
  clcd_putch(value / 10 + '0', addr);
  clcd_putch(value % 10 + '0', addr + 1);
}

static void show_time(void) {
  print_2digit(minutes, LINE1(7));
  print_2digit(seconds, LINE1(10));
}

/*-------------- Cooking ----------------*/

static void start_cooking(void) {
  screen = RUN_SCREEN;
  clcd_clear();
  clcd_print("TIME = 00:00", LINE1(0));
  clcd_print("4.Start/Resume", LINE2(0));
  clcd_print("5.Pause", LINE3(0));
  clcd_print("6.Stop", LINE4(0));
  show_time();

  ms_count = 0;
  one_sec_flag = 0;
  TMR2 = 0;
  running = 1;
  FAN = 1;
  TMR2ON = 1;
}
static void stop_cooking(void) {
  TMR2ON = 0;
  running = 0;
  FAN = 0;
}
 

static void SET_TIME(void) {
  unsigned int value = 0;

  clcd_clear();
  clcd_print("SET TIME (MM:SS)", LINE1(0));
  clcd_print("TIME- 00:00", LINE2(0));
  clcd_print("*:CLEAR    #:ENTER", LINE4(0));

  while (1) {
    unsigned char k = read_key(STATE);

    if (k >= '0' && k <= '9') {
      value = (value % 1000) * 10 + (k - '0');
    } else if (k == '*') {
      value = 0;
    } else if (k == '#' && value != 0)
      break;
    else {
      continue;
    }
    print_2digit(value / 100, LINE2(6));
    print_2digit(value % 100, LINE2(9));
  }
  minutes = value / 100;
  seconds = value % 100;
  if (seconds > 59) {
    seconds = 59;
  }
}

void main(void) {
  ADCON1 = 0x06;
  TRISCbits.TRISC0 = 0;
  PORTCbits.RC0 = 0;

  init_clcd();
  init_matrix();

  draw_block_row(LINE1(0));
  clcd_print(" Powering ON", LINE2(0));
  clcd_print("Microwave Oven", LINE3(0));
  draw_block_row(LINE4(0));
  __delay_ms(2000);

  show_menu();

  while (1) {
    unsigned char key = read_key(STATE);

    if (key == '1') {
      clcd_clear();
      clcd_print(POWER_STR, LINE2(0));
      __delay_ms(3000);
      SET_TIME();
      start_cooking();
    } else if (key == '2') {
      SET_TIME();
      start_cooking();
    } else if (key == '3') {
      clcd_clear();
      clcd_print("SET TEMP.(C)", LINE1(0));
      clcd_print("TEMP :000", LINE2(0));
      clcd_print("*CLEAR  #:ENTER", LINE4(0));
    } else if (key == '4') {
      minutes = 0;
      seconds = 30;
      start_cooking();
    } else if (key == '6') {
      show_menu();
    }
  }
}