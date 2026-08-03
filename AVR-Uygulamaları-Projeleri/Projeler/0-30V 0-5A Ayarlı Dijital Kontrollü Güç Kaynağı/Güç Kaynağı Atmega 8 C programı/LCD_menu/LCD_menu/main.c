/*
 * LCD_menu.c
 *
 * Created: 16.12.2025 00:35:45
 * Author : Ferhat
 */ 

#define F_CPU 4000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include "hc595.h"
#include "hc595.c"
#include "lcd.h"
#include "lcd.c"
#include "ADC.h"
#include "ADC.c"

FILE lcd_str = FDEV_SETUP_STREAM(lcd_data, NULL,_FDEV_SETUP_WRITE);

void menu_cursor(int8_t);
void menuler(int8_t);
void gerilim_ayar(int16_t *,uint8_t *, int8_t *);
void akim_ayar(int16_t *,uint8_t *, int8_t *);
void ana_menu(uint8_t *, int8_t *);
float vadc_ort(void);
float aadc_ort(void);
int main(void)
{
	stdout = stdin = &lcd_str;
	int8_t menu = 0;
	uint8_t giris = 0;
	int16_t volt_dac = 0;
	int16_t akim_dac = 0;
	float v_out = 0;
	float a_out = 0;
	PORTB = 0x00;
	DDRB = (0<<DDB0) | (0<<DDB1) | (0<<DDB2);
	DDRB = (1<<DDB3) | (1<<DDB4) | (1<<DDB5) | (1<<DDB6) | (1<<DDB7);
	DDRD = (1<<DDD7);
	ADC_init(ADC_VREF_AVCC);
    lcd_init();
	lcd_setcursor(0,1);
	lcd_string("Lütfen Bekleyiniz!");
	_delay_ms(2000);	
	lcd_clear();
    while (1) 
    {
		lcd_setcursor(15,2);
		lcd_data((giris+0x30));
		if(bit_is_clear(PINB,2)){
			while(bit_is_clear(PINB,2));
			++giris; 
			if(giris>1) giris = 0;
		}
		ana_menu(&giris,&menu);
		menuler(menu);
		menu_cursor(menu);
		gerilim_ayar(&volt_dac, &giris, &menu);
		akim_ayar(&akim_dac, &giris, &menu);
		if(volt_dac>0 && akim_dac>0 && menu == 0 && giris == 1)
		{
			lcd_clear();
			shiftOutV(volt_dac);
			shiftOutA(akim_dac);
			while(volt_dac>0 && akim_dac>0 && menu == 0 && giris == 1)
			{
				v_out = vadc_ort() * 0.02982f;
				a_out = aadc_ort() * 0.0062f;
				
				lcd_setcursor(0,1);
				lcd_string("Vout = ");
				printf("%2d.%02d",(int)v_out, (int)(v_out*100)%100);
				_delay_ms(120);
				lcd_setcursor(0,2);
				lcd_string("Aout= ");
				printf("%d.%03d",(int)a_out, (int)(a_out*1000)%1000);
				_delay_ms(120);
				if(bit_is_clear(PINB,2))
				{
					while(bit_is_clear(PINB,2));
					--giris;
					menu = 0;
					shiftOutV(0);
					shiftOutA(0);
					lcd_clear();
					break;
				}
			}
		}
	}
}

void ana_menu(uint8_t *a, int8_t *b)
{
	while(!(*a == 1))
	{
		lcd_setcursor(15,2);
		lcd_data(((*a)+0x30));
		if(bit_is_clear(PINB,2)){
			while(bit_is_clear(PINB,2));
			++(*a);
			if(*a>1) *a = 0;
		}
		if(bit_is_clear(PINB,0)){
			while(bit_is_clear(PINB,0));
			++(*b);
			if(*b>2) *b = 0;
		}
		if(bit_is_clear(PINB,1)){
			while(bit_is_clear(PINB,1));
			--(*b);
			if(*b<0) *b = 2;
		}
		lcd_setcursor(0,2);
		lcd_data(((*b)+0x30));
		menuler(*b);
		menu_cursor(*b);
	}
}

void menu_cursor(int8_t secim)
{
		if(secim < 1)
		{
			lcd_setcursor(1,1);
			lcd_data(' ');
			lcd_setcursor(1,2);
			lcd_data(' ');
		}
		else
			{
			if(secim%2 == 0)
			{
				lcd_setcursor(1,1);
				lcd_data(' ');
				lcd_setcursor(1,2);
				lcd_data('>');
			}
			if(secim%2==1)
			{
				lcd_setcursor(1,2);
				lcd_data(' ');
				lcd_setcursor(1,1);
				lcd_data('>');
			}
		}
	}
		
void menuler(int8_t menu)
{
	if(menu==0 || menu==1 || menu==2)
	{
		lcd_setcursor(2,1);
		lcd_string("Gerilim Ayari");
		lcd_setcursor(2,2);
		lcd_string("Akim Ayari");
	}
}

void gerilim_ayar(int16_t *vdac, uint8_t *b_in, int8_t *mdeger)
{
	float volt = 0.0;
	if(*mdeger==1 && *b_in==1)
	{
		lcd_clear();
		while(*mdeger==1 && *b_in==1)
		{
			if(bit_is_clear(PINB,0))
			{
				_delay_ms(100);
				++*vdac;
				if(*vdac > 255) *vdac=0;
			}
			if(bit_is_clear(PINB,1))
			{
				_delay_ms(100);
				--*vdac;
				if(*vdac < 0) *vdac= 255;
			}
			lcd_setcursor(0,1);
			lcd_string("Gerilim Degeri= ");
			lcd_setcursor(5,2);
			volt = *vdac * 0.12f;
			printf("%02d.%02d", (int)volt,(int)(volt*100)%100);
			if(bit_is_clear(PINB,2))
			{
				while(bit_is_clear(PINB,2));
				--*b_in;
				lcd_clear();
				break;
			}
		}	
	}
}

void akim_ayar(int16_t *adac, uint8_t *b_in, int8_t *mdeger)
{
	float akim = 0.0;
	if(*mdeger==2 && *b_in==1)
	{
		lcd_clear();
		while(*mdeger==2 && *b_in==1)
		{
			if(bit_is_clear(PINB,0))
			{
				_delay_ms(200);
				*adac += 5;
				if(*adac > 255) *adac=0;
			}
			if(bit_is_clear(PINB,1))
			{
				_delay_ms(200);
				*adac -= 5;
				if(*adac < 0) *adac= 255;
			}
			lcd_setcursor(0,1);
			lcd_string("Akim Degeri= ");
			lcd_setcursor(5,2);
			akim = *adac * 0.02f;
			printf("%02d.%02d", (int)akim,(int)(akim*100)%100);
			if(bit_is_clear(PINB,2))
			{
				while(bit_is_clear(PINB,2));
				--*b_in;
				lcd_clear();
				break;
			}
		}		
	}
}
float vadc_ort(void)
{
	uint16_t vin_adc[50]={0};
	uint16_t vtop = 0;
	float vort = 0;
	for(uint8_t i=0; i<50 ; ++i)
	{
		vin_adc[i]=ADC_read(0);
		_delay_ms(1);
		vtop += vin_adc[i];
	}
	vort = (float)(vtop / 50);
	return vort;
}
float aadc_ort(void)
{
	uint16_t ain_adc[50]={0};
	uint16_t atop = 0;
	float aort = 0;
	for(uint8_t i=0; i<50 ; ++i)
	{
		ain_adc[i]=ADC_read(1);
		_delay_ms(1);
		atop += ain_adc[i];
	}
	aort = (float)(atop / 50);
	return aort;
}