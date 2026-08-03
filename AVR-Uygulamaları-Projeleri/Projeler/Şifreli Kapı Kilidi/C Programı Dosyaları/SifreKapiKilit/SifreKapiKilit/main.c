/*
 * SifreKapiKilit.c
 *
 * Created: 20.04.2026 22:33:03
 * Author : Ferhat
 */ 
#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include "lcd.h"
#include "keypad.h"
#include "motor.h"
#include "menu.h"
#include "adc.h"
#include "halleffect.h"
#include "time.h"


int main(void)
{
	// JTAG'i yazýlýmla devre dýþý býrakmak için:
	MCUCSR |= (1<<JTD); // Birinci yazýþ
	MCUCSR |= (1<<JTD); // Ýkinci yazýþ (4 çevrim içinde olmalý)
    lcd_init();
	lcd_clear();
	acilisEkran();
	lcd_clear();
	motor_init();
	motor_stop();
	keypad_init();
	sensor_input_init();
	uint8_t key_debounce = 0;
	ilk_konum();
	adc_init(ADC_REF_AVCC, ADC_PS_64);
	timer_init();
	sei();
    while (1) 
    {
		
		keypad_oku(&anlik_deger, 10);
		
		key_debounce = debounce_keypad(anlik_deger, 5);
		
		adc_offset();
		
		rampa_adc_read();
		
		kilit_durum();
		
		motor_kontrol();
		
		sistem_kontrol(key_debounce);
		
	}
}

