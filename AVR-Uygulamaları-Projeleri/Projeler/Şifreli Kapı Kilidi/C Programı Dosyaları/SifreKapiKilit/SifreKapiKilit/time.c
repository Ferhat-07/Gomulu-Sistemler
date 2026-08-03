#include <avr/io.h>
#include <avr/interrupt.h>
#include "time.h"

struct timer_hafiza zaman_1;
struct timer_hafiza zaman_2;
struct timer_hafiza zaman_3;
struct timer_hafiza zaman_4;
struct timer_hafiza zaman_5;

volatile uint16_t systick = 0;

void timer_init(void){
	TIFR |= (1 << OCF0);									//OCR0 karþýlaþtýrma kesme bayraðýný temizle
	TCCR0 |= (1 << WGM01) | (1 << CS00) | (1 << CS01);		//prescaler 64 CTC mod timer. 
	OCR0 = 124;												//1ms tick
	TIMSK |= (1 << OCIE0);									//OCR0 kemesini aktif et
}

ISR(TIMER0_COMP_vect){
	systick++;
}

uint8_t timer_ton(struct timer_hafiza *t, uint16_t zaman, struct timer_hafiza *r){
	if(r -> reset == 1){
		cli();
		t -> last_time  = systick;
		sei();
		r -> reset = 0; 
	}																// kullanýmdan hemen önce mutlaka reset ver
	if(systick - t->last_time >= zaman){								// döngüler içinde kullaným esnasýnda sýfýrla 
		return 1;													//Kendi döngüsü içinde sýfýrlanmazsa daima 1 verir. 
	}
	return 0;
}

uint8_t timer_toff(struct timer_hafiza *t, uint16_t zaman, struct timer_hafiza *r){
	if(r -> reset== 1){
		cli();
		t->last_time = systick;
		sei();
		r -> reset = 0;
	}													//kullanýmýn hemen sonrasýnda iþi bittiðinde sýfýrla
	if(systick - t->last_time < zaman ){					//deðili tondur.
		return 1;
	}
	return 0;
}

//Timerlarý sýralý iþlemlerde kullanýrken static sýfýrlandýðý sürece sýkýntý  deðil lakin ayný zamaný paylaþanlarda ayný fonksiyon çaðýrýlýrsa yanlýþ çalýþýr. 
// burada imdada global deðiþkenler veya structlar yetiþir.