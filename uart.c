#include "config.h"
#include "uart.h"
#include <avr/io.h>

#define UBRR_VALUE ((F_CPU / (16UL * BAUD)) - 1)

void uart_init(void)
{
    UBRR0H = (uint8_t)(UBRR_VALUE >> 8);
    UBRR0L = (uint8_t)UBRR_VALUE;

    UCSR0A = 0;
    UCSR0B = (1 << TXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

static void uart_send_char(char c)
{
    while (!(UCSR0A & (1 << UDRE0)))
    {
    }

    UDR0 = c;
}

void uart_print(const char *text)
{
    while (*text)
    {
        uart_send_char(*text);
        text++;
    }
}

void uart_print_number(uint16_t number)
{
    char buffer[6];
    uint8_t i = 0;

    do
    {
        buffer[i++] = '0' + (number % 10);
        number /= 10;
    }
    while (number > 0);

    while (i > 0)
    {
        uart_send_char(buffer[--i]);
    }
}
