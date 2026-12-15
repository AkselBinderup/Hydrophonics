// #define F_CPU 16000000UL
// #define BAUD 9600UL
// #define UBRR_VALUE ((F_CPU / (16UL * BAUD)) - 1)

// #include <avr/io.h>
// #include <util/delay.h>
// #include <stdint.h>

// #define DRY_THRESHOLD 350
// #define PUMP_ON_MS 1000
// #define SOAK_WAIT_SEC 3
// #define POLL_WAIT_MS 500
// #define ADC_SAMPLES 10
// #define MAX_DOSES 15
// #define PUMP_PIN PD2

// void uart_init(void)
// {
//     UBRR0H = (uint8_t)(UBRR_VALUE >> 8);
//     UBRR0L = (uint8_t)UBRR_VALUE;

//     UCSR0A = 0;
//     UCSR0B = (1 << TXEN0);
//     UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
// }

// void uart_send_char(char c)
// {
//     while (!(UCSR0A & (1 << UDRE0)))
//     {
//     }

//     UDR0 = c;
// }

// void uart_print(const char *text)
// {
//     while (*text)
//     {
//         uart_send_char(*text);
//         text++;
//     }
// }

// void uart_print_number(uint16_t number)
// {
//     char buffer[6];
//     uint8_t i = 0;

//     do
//     {
//         buffer[i++] = '0' + (number % 10);
//         number /= 10;
//     }
//     while (number > 0);

//     while (i > 0)
//     {
//         uart_send_char(buffer[--i]);
//     }
// }

// // Initialize relay - Active LOW
// void pump_init(void)
// {
//     PORTD |= (1 << PUMP_PIN);
//     DDRD |= (1 << PUMP_PIN);
// }

// // Activate relay
// void pump_on(void)
// {
//     PORTD &= ~(1 << PUMP_PIN);
//     uart_print("Pump ON - Relay LOW\r\n");
// }

// // Deactivate relay
// void pump_off(void)
// {
//     PORTD |= (1 << PUMP_PIN);
//     uart_print("Pump OFF - Relay HIGH\r\n");
// }
// // Initialize ADC
// void adc_init(void)
// {
//     DDRC &= ~(1 << PC0);
//     PORTC &= ~(1 << PC0);

//     ADMUX = (1 << REFS0);

//     ADCSRA = (1 << ADEN)
//            | (1 << ADPS2)
//            | (1 << ADPS1)
//            | (1 << ADPS0);

//     DIDR0 |= (1 << ADC0D);
// }

// // Read ADC value
// uint16_t adc_read(void)
// {
//     ADCSRA |= (1 << ADSC);

//     while (ADCSRA & (1 << ADSC))
//     {
//     }

//     return ADC;
// }

// // Calculate average moisture value
// uint16_t moisture_read(void)
// {
//     uint16_t sum = 0;

//     for (uint8_t i = 0; i < ADC_SAMPLES; i++)
//     {
//         sum += adc_read();
//         _delay_ms(10);
//     }

//     return sum / ADC_SAMPLES;
// }

// // Wait a number of seconds
// void wait_seconds(uint16_t seconds)
// {
//     while (seconds > 0)
//     {
//         _delay_ms(1000);
//         seconds--;
//     }
// }

// // Main program
// int main(void)
// {
//     uint8_t doses = 0;

//     pump_init();
//     uart_init();
//     adc_init();

//     uart_print("\r\nSystem starting...\r\n");

//     _delay_ms(1000);
//     adc_read();

//     uart_print("System ready.\r\n");

//     while (1)
//     {
//         uint16_t moisture = moisture_read();

//         uart_print("\r\nADC value: ");
//         uart_print_number(moisture);
//         uart_print("\r\n");

//         if (moisture > DRY_THRESHOLD)
//         {
//             uart_print("Soil is DRY\r\n");

//             // Safety stop
//             if (doses >= MAX_DOSES)
//             {
//                 pump_off();

//                 uart_print("WARNING: Maximum doses reached!\r\n");
//                 uart_print("Reset required.\r\n");

//                 while (1)
//                 {
//                 }
//             }

//             doses++;

//             uart_print("Watering dose: ");
//             uart_print_number(doses);
//             uart_print("\r\n");

//             pump_on();

//             // Check moisture during watering
//             for (uint16_t i = 0;
//                  i < PUMP_ON_MS / 100;
//                  i++)
//             {
//                 moisture = moisture_read();

//                 if (moisture <= DRY_THRESHOLD)
//                 {
//                     break;
//                 }
//             }

//             // Always stop the pump
//             pump_off();

//             uart_print("ADC after watering: ");
//             uart_print_number(moisture);
//             uart_print("\r\n");

//             uart_print("Waiting 3 seconds...\r\n");

//             wait_seconds(SOAK_WAIT_SEC);
//         }
//         else
//         {
//             doses = 0;

//             pump_off();

//             uart_print("Soil is MOIST\r\n");
//             uart_print("Pump remains OFF\r\n");

//             _delay_ms(POLL_WAIT_MS);
//         }
//     }

//     return 0;
// }