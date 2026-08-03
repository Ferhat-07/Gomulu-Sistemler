#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "halleffect.h"
#include "time.h"
#include "motor.h"

motorYon yon;
motorRampa rampa; 
int16_t guncel_pwm = 0;

void motor_init(void){
	DDRD |= (1<<DDD0) | (1<<DDD1) | (1<<DDD4) | (1<<DDD5);        // H köprüsü için öýkýþlar ayarlandý
	PORTD &= ~((1<<PD0) | (1<<PD1) | (1<<PD4) | (1<<PD5));		  // ilk çýkýþlarý 0 yap
	TCCR1A |= (1 << WGM10) | ( 1<< COM1A1) | (1 << COM1B1);		  // pwm çýkýþý non-invert olarak ayarlandý 
	TCCR1B |= (1 << WGM12) | (1 << CS10);					// prescaler 1 ve TOP 0xFF  Fpwm= 8000000/(1*(255+1)) = 31.25 kHz
	OCR1A = 0;
	OCR1B = 0;
}

void motor_cw(unsigned char duty_cycle){
	TCCR1A &= ~(1 << COM1A1);
	PORTD &= ~(1 << PD1);
	_delay_us(50);
	TCCR1A |= (1 << COM1B1);
	PORTD |= (1 << PD0);		  //Saat yönü P Kanal Mosfeti Aç
	OCR1B = (duty_cycle & 0xFF);  //Saat yönü N kanal Mosfete PWM uygula.
}

void motor_ccw(unsigned char duty_cycle){
	TCCR1A &= ~(1 << COM1B1);
	PORTD &= ~(1 << PD0);
	_delay_us(50);
	TCCR1A |= (1 << COM1A1);
	PORTD |= (1 << PD1);		  //Saat yönü tersi P Kanal Mosfeti Aç
	OCR1A = (duty_cycle & 0xFF);  //Saat yönü tersi N kanal Mosfete PWM uygula.
}

void motor_stop(void){
	PORTD &= ~((1 << PD0) | (1 << PD1)); //P kanal mosfetler kesimde
	TCCR1A &= ~(1 << COM1A1);
	TCCR1A &= ~(1 << COM1B1);
	OCR1A = 0;							/* N kanal mosfetler kesimde */					
	OCR1B = 0;							/* "	"		"		"	 */
}

void m_rampa(motorYon y, motorRampa r, uint8_t max_dcycle){
	static uint16_t son_zaman = 0;
	if(r == RAMPA_SIFIRLA){
		guncel_pwm = 0;
		motor_stop();
		return;	
	}
	if((systick % 5 == 0) && (son_zaman != systick)){
		son_zaman = systick;
		if(r == KALKIS){
			guncel_pwm += 10;
			if(guncel_pwm > max_dcycle)
				guncel_pwm = max_dcycle;			
		}
		if(r == DURUS){
			guncel_pwm -= 10;
			if(guncel_pwm <= 0){
				guncel_pwm = 0;
			}
		}
		if(r == DURUS && guncel_pwm == 0){
			motor_stop();
		}
		else{
			if(y == CW)
				motor_cw(guncel_pwm);
			if(y == CCW)
				motor_ccw(guncel_pwm);
		}
	}		
}

void motor_kontrol(void){
	switch(kilit){
		case SURGU_ARADA:
			kilit = KAPI_KAPANIYOR;
			if((kilitStatus == KAPI_KAPALI) || (!(PIND & (1 << 2))))
				kilit = KAPI_KAPALI;
		break;
		
		case  KAPI_KAPANIYOR:
			m_rampa(CW, KALKIS, 220);
			if((kilitStatus == KAPI_KAPALI) || (!(PIND & (1 << 2))))
				kilit = KAPI_KAPALI;	
		break;
		
		case KAPI_ACILIYOR:
			m_rampa(CCW, KALKIS, 220);
			if((kilitStatus == KAPI_ACIK) || (!(PIND & (1 << 3))))
				kilit = KAPI_ACIK;
		break;
		
		case KAPI_KAPALI:
			m_rampa(CW, DURUS, 220);
		break;
		
		case KAPI_ACIK:
			m_rampa(CCW, DURUS, 220);
		break;
		
		case KILIT_YON_ARADA :
			m_rampa(CW, DURUS, 220);
		break;
		
		case ACILMA_YON_ARADA :
			m_rampa(CCW, DURUS, 220);
		break;
		
		case HATA_STALL:
			m_rampa(CW, RAMPA_SIFIRLA, 220);
			motor_stop();		
		break;
	}
}