#include <xc.h>
#include "clcd.h"
#include "keypad.h"

#pragma config FOSC = HS  
#pragma config WDTE = OFF     
#pragma config PWRTE = ON     
#pragma config BOREN = ON
#pragma config LVP = OFF      
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#define BLOCK 0xFF
#define MICROWAVE_OUTPUT PORTCbits.RC0

#define POWER_STR "POWER = 900W"

unsigned char minutes =0;
unsigned char seconds =0;
unsigned char key;
unsigned char count =0;

static void draw_block_row(unsigned char line)
{
    for (unsigned char i = 0; i < 16; i++)
        clcd_putch(BLOCK, line + i);
}

static void show_menu(void)
{
  clcd_clear();

    clcd_print("1.Micro",      LINE1(0));
    clcd_print("2.Grill",      LINE2(0));
    clcd_print("3.Convection", LINE3(0));
    clcd_print("4.Start",      LINE4(0));
}

static void  SET_TIME(void){
        clcd_clear();

        minutes = 0;
        seconds = 0;
        count   = 0;

        clcd_print("SET TIME(MM::SS) ", LINE1(0));
        clcd_print("TIME- 00:00",       LINE2(0));
        clcd_print("*:CLEAR  #:ENTER",  LINE4(0));
        while(1){
       key = read_key(STATE);
       if()
          


        }
}

void main(void)
{

    ADCON1 = 0x0F;

    TRISAbits.TRISA5 = 1;
    PORTCbits.RC0 = 0;

    init_clcd();
    init_matrix();

    draw_block_row(LINE1(0));
    clcd_print("  Powering ON", LINE2(0));  
    clcd_print(" Microwave Oven", LINE3(0)); 
    draw_block_row(LINE4(0));

    __delay_ms(2000);   

    show_menu();


 while (1) {

     unsigned char key = read_key(STATE);
          if(key =='1'){
               clcd_clear();
               clcd_print(POWER_STR,LINE2(0));
           }
             if(key == '2'){
              SET_TIME();
            }
            if(key == '3'){
               clcd_clear();
               clcd_print("SET TIME.(C))",LINE1(0));
               clcd_print("TEMP:000",LINE2(0));
               clcd_print("*:CLEAR  #:ENTER",LINE4(0));
            }
              if(key == '4'){
               clcd_clear();
               clcd_print("TIME = 00:30 ",LINE1(0));
               clcd_print("4.Start/Resume",LINE2(0));
               clcd_print("5.Pause",LINE3(0));
               clcd_print("6.Stop",LINE4(0));
            }
    }
}