#ifndef KEYPAD_H
#define KEYPAD_H

#define ROWS_DDR  TRISD
#define COL_DDR   TRISB

#define STATE 1
#define LEVEL 0

#define RELEASED 0xFF

void init_matrix(void);
unsigned char read_key(unsigned char mode);

#endif