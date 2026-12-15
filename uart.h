#ifndef UART_H
#define UART_H

#include <stdint.h>

void uart_init(void);
void uart_print(const char *text);
void uart_print_number(uint16_t number);

#endif
