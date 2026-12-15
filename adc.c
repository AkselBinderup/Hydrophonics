#include "config.h"
#include "adc.h"
#include <avr/io.h>
#include <util/delay.h>

void adc_init(void)
{
    DDRC &= ~(1 << PC0);
    PORTC &= ~(1 << PC0);

    ADMUX = (1 << REFS0);

    ADCSRA = (1 << ADEN)
           | (1 << ADPS2)
           | (1 << ADPS1)
           | (1 << ADPS0);

    DIDR0 |= (1 << ADC0D);
}

uint16_t adc_read(void)
{
    ADCSRA |= (1 << ADSC);

    while (ADCSRA & (1 << ADSC))
    {
    }

    return ADC;
}

uint16_t moisture_read(void)
{
    uint16_t sum = 0;

    for (uint8_t i = 0; i < ADC_SAMPLES; i++)
    {
        sum += adc_read();
        _delay_ms(ADC_SAMPLE_DELAY_MS);
    }

    return sum / ADC_SAMPLES;
}
