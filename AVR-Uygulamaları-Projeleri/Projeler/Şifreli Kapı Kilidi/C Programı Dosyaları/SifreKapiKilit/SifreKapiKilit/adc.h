#ifndef ADC_H
#define ADC_H

#define ADC_REF_AREF 0x00		/* ADC reference values*/ 
#define ADC_REF_AVCC  0x40
#define ADC_REF_INTERNAL 0XC0   

#define ADC_PS_2 0X01		/* Prescaler Values*/
#define ADC_PS_4 0X02
#define ADC_PS_8 0X03
#define ADC_PS_16 0X04
#define ADC_PS_32 0X05
#define ADC_PS_64 0X06
#define ADC_PS_128 0X07

void adc_init(unsigned char, unsigned int);
uint16_t adc_read(unsigned char);
uint16_t adc_avg(unsigned char);
void adc_offset(void);
void rampa_adc_read(void);

#endif