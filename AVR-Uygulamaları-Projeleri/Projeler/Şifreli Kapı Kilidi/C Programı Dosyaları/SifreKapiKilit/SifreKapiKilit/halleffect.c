#include <avr/io.h>
#include <avr/interrupt.h>
#include "halleffect.h"
#include "motor.h"
#include "time.h"
#include "menu.h"
#include "lcd.h"


volatile uint8_t on_hall = 0;
volatile uint8_t arka_hall = 0;

kilitDurum kilit = 100;
kilitDurum kilitStatus = SURGU_ARADA;

ISR(INT0_vect)
{
	on_hall = 1;
	arka_hall = 0;
}

ISR(INT1_vect)
{
	arka_hall = 1;
	on_hall = 0;
}

void sensor_input_init(void){
	DDRD &= ~((1 << DDD2) | (1 << DDD3));  //INT0 ve INT1 Giriþ Tanýmlandý
	MCUCR = (1 << ISC01) | (1 << ISC11); // kesmeler düþen kenarda
	GICR = (1 << INT0) | (1 << INT1);	 //INT0 ve INT1 aktif edildi
}


void ilk_konum(void){
	if(!(PIND & (1 << 2))){
		on_hall = 1;				
		arka_hall = 0;
		kilitStatus = KAPI_KAPALI;
	}
	else if(!(PIND & (1 << 3))){			//Ýlk enerji verildiðinde ve stall durumunda 
		arka_hall = 1;						//kalýnan konumu tesbit ederiz.
		on_hall = 0;
		kilitStatus = KAPI_ACIK;
	}
	else if(PIND & (1 << 2) && PIND & (1 << 3)){
		on_hall = 0;
		arka_hall = 0;	
		kilitStatus = SURGU_ARADA;
	}	
}

void kilit_durum(void){
	static uint8_t asama_1 = 0;
	
	if(PIND & (1 << 2) && PIND & (1 << 3)){
		if(sistem == KILIT_ACILIYOR || sistem == KILIT_KAPANIYOR){
			if(asama_1 == 0){
				zaman_3.reset = 1;
				asama_1 = 1;
			}
	 
			if(timer_ton(&zaman_3, 5500, &zaman_3)){
				if((arka_hall == 1 && PIND & (1 << 2))){
					kilitStatus = KILIT_YON_ARADA;
				}
				else if((on_hall == 1 && PIND & (1 << 3))){
					kilitStatus = ACILMA_YON_ARADA;
				}
				asama_1 = 0;
			}
			return;	
		}
	}
	else{
		asama_1 = 0;
	}
		
	if(arka_hall == 0 && on_hall == 1){
		kilitStatus = KAPI_KAPALI;
	}
	else if(arka_hall == 1 && on_hall == 0){
		kilitStatus = KAPI_ACIK;
	}
	else if(arka_hall == 0 && on_hall == 0){
		kilitStatus = SURGU_ARADA;
	}	
}


