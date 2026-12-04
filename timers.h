#ifndef TIMERS_H
#define TIMERS_H

extern volatile unsigned int ms_count;
extern volatile unsigned char one_sec_flag;

void init_timer2(void);
void start_timer(void);
void resume_timer(void);
void stop_timer(void);

#endif