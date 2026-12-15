#include "config.h"
#include "timer.h"
#include <util/delay.h>

void wait_seconds(uint16_t seconds)
{
    while (seconds > 0)
    {
        _delay_ms(1000);
        seconds--;
    }
}

void wait_startup(void)
{
    _delay_ms(STARTUP_WAIT_MS);
}

void wait_poll_interval(void)
{
    _delay_ms(POLL_WAIT_MS);
}
