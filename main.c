#include "config.h"
#include "uart.h"
#include "pump.h"
#include "adc.h"
#include "timer.h"
#include <stdint.h>

int main(void)
{
    uint8_t doses = 0;

    pump_init();
    uart_init();
    adc_init();

    uart_print("\r\nSystem starting...\r\n");

    wait_startup();
    adc_read();

    uart_print("System ready.\r\n");

    while (1)
    {
        uint16_t moisture = moisture_read();

        uart_print("\r\nADC value: ");
        uart_print_number(moisture);
        uart_print("\r\n");

        if (moisture > DRY_THRESHOLD)
        {
            uart_print("Soil is DRY\r\n");

            // Safety stop
            if (doses >= MAX_DOSES)
            {
                pump_off();

                uart_print("WARNING: Maximum doses reached!\r\n");
                uart_print("Reset required.\r\n");

                while (1)
                {
                }
            }

            doses++;

            uart_print("Watering dose: ");
            uart_print_number(doses);
            uart_print("\r\n");

            pump_on();

            for (uint16_t i = 0;
                 i < PUMP_ON_MS / PUMP_CHECK_INTERVAL_MS;
                 i++)
            {
                moisture = moisture_read();

                if (moisture <= DRY_THRESHOLD)
                {
                    break;
                }
            }

            pump_off();

            uart_print("ADC after watering: ");
            uart_print_number(moisture);
            uart_print("\r\n");

            uart_print("Waiting ");
            uart_print_number(SOAK_WAIT_SEC);
            uart_print(" seconds...\r\n");

            wait_seconds(SOAK_WAIT_SEC);
        }
        else
        {
            doses = 0;

            pump_off();

            uart_print("Soil is MOIST\r\n");
            uart_print("Pump remains OFF\r\n");

            wait_poll_interval();
        }
    }

    return 0;
}
