#include "config.h"
#include "pump.h"
#include "uart.h"
#include <avr/io.h>

void pump_init(void)
{
    PORTD |= (1 << PUMP_PIN);
    DDRD |= (1 << PUMP_PIN);
}

void pump_on(void)
{
    PORTD &= ~(1 << PUMP_PIN);
    uart_print("Pump ON - Relay LOW\r\n");
}

void pump_off(void)
{
    PORTD |= (1 << PUMP_PIN);
    uart_print("Pump OFF - Relay HIGH\r\n");
}
