#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

void wait_seconds(uint16_t seconds);
void wait_startup(void);
void wait_poll_interval(void);

#endif
