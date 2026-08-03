/*
 * 0_9999_Counter.c
 *
 * Created: 18.06.2026 21:06:48
 * Author : Ferhat
 */ 
#define F_CPU 4000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#define DISP_DATA_PORT PORTB
#define DISP_DIGIT_GIRIS_PORT PORTD 
#define DIGIT1 PD0
#define DIGIT2 PD1
#define	DIGIT3 PD2
#define	DIGIT4 PD3
#define YUKARI PIND4
#define	ASAGI PIND5
#define	RESET PIND6

uint8_t birler = 0, onlar = 0 , yuzler = 0, binler = 0, i = 0;
int16_t sayac = 0;
const uint8_t sayilar[10]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};

void dortdigit_bul(void);
void startup(void);

void mcu_init(){
	DDRB = 0xFF;
	DDRD = 0x0F;
	PORTB = 0x00;
	PORTD &= ~(0x0F);	
	
	// Timer0 Ayarý: 2 ms'de bir kesme
	TCCR0A = (1 << WGM01);              // CTC Modu
	TCCR0B = (1 << CS01) | (1 << CS00); // 64 Prescaler
	OCR0A = 125;                        // 2 ms periyot
	TIMSK |= (1 << OCIE0A);
}
ISR(TIMER0_COMPA_vect){
	i++;
	DISP_DIGIT_GIRIS_PORT &= 0xF0; // Kapat
	switch(i){
		case 1:
			DISP_DATA_PORT = sayilar[binler];
			DISP_DIGIT_GIRIS_PORT = (1<<DIGIT1);
		break;
		
		case 2:
			DISP_DATA_PORT = sayilar[yuzler];
			DISP_DIGIT_GIRIS_PORT = (1<<DIGIT2);
		break;
			
		case 3:
			DISP_DATA_PORT = sayilar[onlar];
			DISP_DIGIT_GIRIS_PORT = (1<<DIGIT3);
		break;
		
		case 4:
			DISP_DATA_PORT = sayilar[birler];
			DISP_DIGIT_GIRIS_PORT = (1<<DIGIT4);
		break;
	}
	
	if(i > 4)i=0;

}

int main(void) {
	mcu_init();
	startup();	
	sei();
	while (1) {
		
		if(!(PIND & (1 << YUKARI))){
			while(!(PIND & (1 << YUKARI)));
			//_delay_ms(20);
			sayac++;
			if(sayac>9999)sayac=0;
		}
		
		if(!(PIND & (1 << ASAGI))){
			while(!(PIND & (1 << ASAGI)));
			//_delay_ms(20);
			sayac--;
			if(sayac<0)sayac=9999;
		}
		if(!(PIND & (1 << RESET))){
			while(!(PIND & (1 << RESET)));
			//_delay_ms(20);
			sayac = 0;
		}	
		dortdigit_bul();
	}
}

void dortdigit_bul(void){		
	if(sayac < 0) sayac = 9999;
	if(sayac > 9999) sayac = 0;
	birler = sayac % 10;
	onlar = (uint16_t)(sayac%100)/10;
	yuzler = (uint16_t)(sayac%1000)/100;
	binler = (uint16_t)sayac / 1000;
}

void startup(void){
	for(uint8_t i = 0 ; i < 3 ; i++){
		DISP_DATA_PORT = 0xFF;
		DISP_DIGIT_GIRIS_PORT = 0x0F;
		_delay_ms(500);
		DISP_DIGIT_GIRIS_PORT = 0x00;
		_delay_ms(500);
	}
}