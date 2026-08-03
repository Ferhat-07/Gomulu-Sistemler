#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "adc.h"
#include "menu.h"
#include "motor.h"
#include "time.h"
#include "halleffect.h"
#include "lcd.h"

int16_t adc_offset_value = 508;
int16_t adc_ramp_value = 0;
int16_t error_adc = 0;

void adc_init(unsigned char ref, unsigned int prescaler){ 
	DDRA = 0x00;
	ADMUX = ref;
	ADCSRA = prescaler;
	ADCSRA |= (1<<ADEN);
}
	
uint16_t adc_read(unsigned char channel){		/* channel = 0-7 */
	while(ADCSRA & (1<<ADSC));
	ADMUX = (ADMUX & 0xC0) | (channel & 0x07); 
	ADCSRA |= (1<<ADSC);
	while(ADCSRA & (1<<ADSC));
	return ADC; 
}

uint16_t adc_avg(unsigned char channel){		// 50 adet ölçüm al en büyük ve en küçüðü bul 50 ölçümden bunlarý çýkar 
	uint16_t adc_values[50];
	uint16_t  max = 0, min = 1024;
	uint16_t toplam = 0, ortalama = 0;
	for(unsigned char i = 0 ; i < 50 ; i++)
	{
		adc_values[i] =  adc_read(channel);
		if(adc_values[i] > max)
			max = adc_values[i];			//max-min bulunuyor ve ölçülen deðerler toplanýyor.
		if(adc_values[i] < min)
			min = adc_values[i];
		
		toplam += adc_values[i];
		_delay_us(100);
	}
	
	ortalama = (uint16_t)(toplam - max - min) / 48;
	return ortalama;
}


void adc_offset(void){
	if((kilit != KAPI_KAPANIYOR) && (kilit != KAPI_ACILIYOR)){	
		if(timer_ton(&zaman_5, 1000, &zaman_5)){		//sistem kapalý konumdayken offset deðerini daima 1 saniyede bir günceller
		adc_offset_value = adc_avg(0);
		zaman_5.reset = 1;
		}
	}
}

void rampa_adc_read(void){	
	if((rampa == KALKIS) && (guncel_pwm >= 220)){					//adc okumalarý kalkýþ rampasý bittikten hemen sonra															
		adc_ramp_value = (int16_t)(adc_avg(0) - adc_offset_value);			//Sistem stabiiteye oturduktan sonra.
		if(adc_ramp_value < 0){
			adc_ramp_value = -adc_ramp_value;
		}
		
		if(adc_ramp_value >= 20){
			error_adc++;
		}
		else if(adc_ramp_value < 20){
			error_adc--;
			if(error_adc < 0){
				error_adc = 0;
			}
		}
		if(error_adc > 20){
			kilit = HATA_STALL;
			sistem = STALL_HATA_KILIT;
			zaman_2.reset = 1;
			error_adc = 0;
		}
	}
	else{
		error_adc = 0;
	}
}