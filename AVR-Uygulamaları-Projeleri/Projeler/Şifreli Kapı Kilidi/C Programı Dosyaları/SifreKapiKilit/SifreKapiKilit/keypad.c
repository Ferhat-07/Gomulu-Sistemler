#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "keypad.h"

char key_map[16] = { '1', '2', '3', 'A',
					 '4', '5', '6', 'B',
					 '7', '8', '9', 'C',
					 '*', '0', '#', 'D'};
					
void keypad_init(void)
{
	DDRB = 0x0F; //0-3 biti çýkýþ yap 4-7 bitleri giriþ yap
	PORTB |= 0xF0; // Pullup aktif edildi
}

uint8_t keyscan(void){
	
	for(unsigned char i = 0 ; i < 4 ; i++){
		PORTB |= 0x0F;
		PORTB &= ~(1 << i);
		for(unsigned char k = 0 ; k < 4 ; k++){
			if(!(PINB & (1 << (k + 4))))
				return key_map[i*4+k];	
		}
	}
	return 0;		
}

uint8_t debounce_keypad(uint8_t anlik_deger, uint8_t debounce_limit){
	static uint8_t sayac = 0, durum = 0, sondeger = 0;
	if(anlik_deger != 0 && durum == 0){
		sondeger = anlik_deger;				//Burada keypada el basýldýmý sorgulanýr
		durum = 1;
		sayac = 0;							//sondeger deðiþkenine keyypadde basýlan deðer alýnýr
	}
	if(sondeger == anlik_deger && durum == 1){		//burada debounce kýsýmý yapýlýyor
		sayac++;									//keypadda ayný tuþa basýlmaya devam ediliyorsa sayac her
		if (sayac >= debounce_limit){				// döngüde bir arttýtýlýyor
			durum = 2;								//sayac debounce limtine ulaþtýysa 						
		}											//kenar tetiklemeli bir þekilde 
		else{										//çýkýþ yapýlcaðý durumu ayarlýyor
			durum = 1;								//debounce limiti dolmadýysa sayacýn 
		}										//arttýrýlacaðý duruma gidiliyor
	}
	else{
		sayac = 0;
	}
	if(durum == 2){						// son deðeri anlik deðere eþitle 
		sondeger = anlik_deger;			//durumu 3 yap
		durum = 3;
		return sondeger;				//deðeri gönder
	}
	if(durum == 3){						//burada elimiz çekmediðimiz sürece 
		if(anlik_deger == 0){			//fonksiyon burrada kilitte kalýr
			sayac = 0;
			durum = 0;
			sondeger = 0;
		}
	}
	return 0;
}