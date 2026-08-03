#include "ADC.h"
uint8_t ADC_REF = 0;
void ADC_init(uint8_t adc_vref)
{
	ADC_PORT = 0x00;
	ADC_REF = adc_vref;
	ADCSRA = PSCALER32 ;
	ADCSRA |=(1<<ADEN);
}

uint16_t ADC_read(uint8_t adc_kanal)
{
	ADMUX = ADC_REF | adc_kanal;
	ADCSRA |= (1<<ADSC);
	while(ADCSRA & 0x40);
	return ADC;
}