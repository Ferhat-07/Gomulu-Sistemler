#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <avr/eeprom.h>
#include "lcd.h"
#include "menu.h"
#include "adc.h"
#include "keypad.h"
#include "motor.h"
#include "time.h"
#include "halleffect.h"

uint8_t sifre[4] ={0};
uint8_t reset = 0;	

sistemKontrol sistem = EEPROM_KONTROL;
//ekranMesaj durum = KILIT_ARADA;

volatile uint8_t anlik_deger = 0;

void keypad_oku(volatile uint8_t *ptrKeypad, uint8_t keypad_ms){
	static uint16_t son_zaman = 0;
	if(systick - son_zaman >= keypad_ms){
		son_zaman = systick;
		*ptrKeypad = keyscan();
	}
}

void acilisEkran(void){
	lcd_setcursor(0,1);
	lcd_string(" SIFRELI KILIT ");
	lcd_setcursor(0,2);
	lcd_string(" FERHAT OZDOGRU ");
	_delay_ms(1000);
	lcd_setcursor(0,1);
	lcd_string("BITIRME PROJESI");
	_delay_ms(1000);
}

uint8_t kontrol_eeprom(void){
	uint8_t okunanDeger[4] ={0};
	uint8_t bos_hane_sayisi = 0;
	eeprom_read_block(&okunanDeger, (const void *) 1, 4);
	for(uint8_t i = 0 ; i < 4 ; i++){
		if(okunanDeger[i] == 0xFF){
			bos_hane_sayisi++;
		}
	}
	return bos_hane_sayisi;
}

uint8_t sifre_iste(uint8_t hane, uint8_t *ptrSifre, uint8_t *reset){
	
	static int8_t i = 0;
	static uint8_t konum = 0;
	if(*reset == 1){
		konum = 0;
		i = 0;
		*reset = 0;
		return 0;
	}
	if(konum == 0){
		lcd_clear();
		lcd_setcursor(0,1);
		lcd_string("SIFREYI GIRINIZ!");
		lcd_setcursor(2,2);
		lcd_string("SIFRE : ");
		lcd_setcursor(10,2);
		lcd_command(LCD_SET_DISPLAY | LCD_DISPLAY_ON
		| LCD_CURSOR_ON | LCD_BLINKING_ON);
		konum = 1;
	}
	else if(konum == 1){
		lcd_setcursor((10 + i), 2);
		if(hane != 0){
			if(hane == '*'){
				i--;
				if(i < 0)
					i = 0;
			}
			else if(hane == '#'){
				i++;
				if(i > 3)
					i = 3;
			}
			else if(hane >= '0' && hane <= '9'){
				ptrSifre[i] = hane;
				lcd_data('*');
			}
			else if(hane == 'A' && i == 3){
				konum = 2;
			}
		}	
	}
	else if(konum == 2){
		lcd_command(LCD_SET_DISPLAY | LCD_DISPLAY_ON
					| LCD_CURSOR_OFF | LCD_BLINKING_OFF);
		konum =3;			
		return 1;
	}
	return 0;
}

void eeprom_yaz(uint8_t *ptrSifre){
	eeprom_write_block((const void *)ptrSifre, (void *) 1, 4);
}

uint8_t sifre_karsilastir(uint8_t *ptrGirSifre){
	uint8_t kaySifre[4] = {0};
	eeprom_read_block((void *)kaySifre, (const void *) 1, 4);
	for(uint8_t i = 0 ; i < 4 ; i++){
		if(ptrGirSifre[i] != kaySifre[i]){
			return 0;
		}
	}
	return 1;		
}



void sistem_kontrol(uint8_t tus){
	static uint8_t eeprom_durum = 255; 
	if(eeprom_durum == 255){
		eeprom_durum = kontrol_eeprom();	//EEprom ilk elektrik verildiðinde bir kere kontrol et.
		lcd_clear();
	}
	
	switch(sistem){
		
		case EEPROM_KONTROL:
			if(eeprom_durum != 0){
				if(timer_toff(&zaman_2, 2000, &zaman_2)){
					lcd_setcursor(0,1);
					lcd_string("EEPROMDA KAYITLI");
					lcd_setcursor(0,2);
					lcd_string("   SIFRE YOK    ");
				}
				else{
					zaman_2.reset = 1;
					lcd_clear();
					sistem = EEPROM_SIFRE_ISTE;
				}
			}
			else{
				if(timer_toff(&zaman_2, 2000, &zaman_2)){
					lcd_setcursor(0,1);
					lcd_string("EEPROMDA KAYITLI");
					lcd_setcursor(0,2);
					lcd_string("   SIFRE VAR    ");
				}
				else{
					reset = 1;
					zaman_2.reset = 1;
					lcd_clear();
					if(kilitStatus == SURGU_ARADA){
						sistem = KILIT_ARADA;
					}
					else if(kilitStatus == KAPI_ACIK){
						sistem = KILIT_ACIK_1;
					}
					else if(kilitStatus == KAPI_KAPALI){
						sistem = KILIT_KAPALI;
					}
					
				}
			}
		break;
		
		case EEPROM_SIFRE_ISTE:
			if(sifre_iste(tus, sifre, &reset)){
				eeprom_yaz(sifre);
				sistem = SIFRE_KAYDEDILDI;
			}
			if(tus == 'C'){
				sistem = KILIT_KAPALI;
				reset = 1;
				lcd_command(LCD_SET_DISPLAY | LCD_DISPLAY_ON
				| LCD_CURSOR_OFF | LCD_BLINKING_OFF);
				zaman_2.reset = 1;
				lcd_clear();
			}
		break;
		
		case SIFRE_KAYDEDILDI:
			if(timer_toff(&zaman_2, 2000, &zaman_2)){
				lcd_setcursor(0,1);
				lcd_string(" SIFRE HAFIZAYA  ");
				lcd_setcursor(0,2);
				lcd_string("  KAYDEDILDI!!!  ");
			}
			else{
				reset = 1;
				zaman_2.reset = 1;
				
				if(kilitStatus == SURGU_ARADA){
					sistem = KILIT_ARADA;
				}
				else if(kilitStatus == KAPI_ACIK){
					sistem = KILIT_ACIK_1;
				}
				else if(kilitStatus == KAPI_KAPALI){
					sistem = KILIT_KAPALI;
				}
			}
		break;
		
		case SIFRE_ISTE:
			if(sifre_iste(tus, sifre, &reset)){
				sistem = SIFRE_KARSILASTIR;
			}
			if(tus == 'C'){
				sistem = KILIT_KAPALI;
				reset = 1;
				lcd_command(LCD_SET_DISPLAY | LCD_DISPLAY_ON
				| LCD_CURSOR_OFF | LCD_BLINKING_OFF);
				zaman_2.reset = 1;
				lcd_clear();
			}
		break;
		
		case SIFRE_KARSILASTIR:
			if(sifre_karsilastir(sifre)){
				sistem = SIFRE_DOGRU;
				zaman_2.reset = 1;
			}
			else{
				sistem = SIFRE_YANLIS;
				zaman_2.reset = 1;
			}
		break;
		
		case SIFRE_DOGRU:
			if(timer_toff(&zaman_2, 2000, &zaman_2)){
				lcd_setcursor(0,1);
				lcd_string("  SIFRE DOGRU   ");
				lcd_setcursor(0,2);
				lcd_string(" KILIT ACILIYOR ");
			}
			else{
				zaman_2.reset = 1;
				lcd_clear();
				sistem = KILIT_ACILIYOR;
			}
		break;
		
		case SIFRE_YANLIS:
			if(timer_toff(&zaman_2, 2000, &zaman_2)){
				lcd_setcursor(0,1);
				lcd_string("  SIFRE YANLIS  ");
				lcd_setcursor(0,2);
				lcd_string("  KAPI KILITLI  ");
			}
			else{
				zaman_2.reset = 1;
				reset = 1;
				sistem = SIFRE_ISTE;
			}	
		break;
		
		case KILIT_ACILIYOR:
		{
			kilit = KAPI_ACILIYOR;
			lcd_setcursor(0,1);
			lcd_string(" KILIT AÇILIYOR ");
			static int8_t k = 15;
			if(timer_ton(&zaman_1,200, &zaman_1)){
				lcd_setcursor(k,2);
				lcd_data(0xFF);
				k--;
				if(k < 0){
					k = 15;
					lcd_string("                ");
				}
				zaman_1.reset = 1;
			}
			if(kilitStatus == KAPI_ACIK){
				zaman_2.reset = 1;
				lcd_clear();
				k = 15;
				kilit = KAPI_ACIK;
				sistem = KILIT_ACIK_1;
			}
			else if(kilitStatus == ACILMA_YON_ARADA){
				lcd_clear();
				k = 15;
				zaman_2.reset = 1;
				sistem = ACILMA_YON_ARADA_HATA;			
			}
		}
		break;
		
		case KILIT_ACIK_1:
			if (timer_toff(&zaman_2, 2000, &zaman_2)){
				lcd_setcursor(0,1);
				lcd_string("   KILIT ACIK   ");
				lcd_setcursor(0,2);
				lcd_string("  KAPATMAK ICIN ");
			}
			else{
				zaman_2.reset = 1;
				lcd_clear();
				sistem = KILIT_ACIK_2;
			}
		break;
		
		case KILIT_ACIK_2:
			if (timer_toff(&zaman_2, 2000, &zaman_2)){
				lcd_setcursor(0,1);
				lcd_string("    C TUSUNA    ");
				lcd_setcursor(0,2);
				lcd_string("    BASINIZ     ");
			}
			else{
				zaman_2.reset = 1;
				lcd_clear();
				sistem = KILIT_ACIK_1;
			}
			if((kilitStatus == KAPI_ACIK || kilitStatus == SURGU_ARADA) && tus == 'C'){
				lcd_clear();
				zaman_2.reset = 1;
		
				if(kilitStatus == SURGU_ARADA){
					kilit = SURGU_ARADA;
				}
				else if(kilitStatus == KAPI_ACIK){
					kilit = KAPI_KAPANIYOR;
				}
				sistem = KILIT_KAPANIYOR;
			}
		break;
		
		case KILIT_KAPANIYOR:
		{	
			kilit = KAPI_KAPANIYOR;
			lcd_setcursor(0, 1);
			lcd_string("KILIT KAPANIYOR ");
			static int8_t l = 0;
			if(timer_ton(&zaman_1, 200, &zaman_1)){
				lcd_setcursor(l, 2);
				lcd_data(0xFF);
				l++;
				if(l > 16){
					l = 0;
					lcd_setcursor(0, 2);
					lcd_string("                ");
				}
				zaman_1.reset = 1;
			}
			if(kilitStatus == KAPI_KAPALI){
				lcd_clear();
				l = 0;
				zaman_2.reset = 1;
				sistem = KILIT_KAPALI;
				kilit = KAPI_KAPALI;
			}	
			else if( kilitStatus == KILIT_YON_ARADA){
				lcd_clear();
				l = 0;
				zaman_2.reset = 1;
				sistem = KILIT_YON_ARADA_HATA;
			}
		}
		break;
		
		case KILIT_KAPALI:
			 if (timer_toff(&zaman_2, 2000, &zaman_2)){
				 lcd_setcursor(0, 1);
				 lcd_string("      KAPI      ");
				 lcd_setcursor(0, 2);
				 lcd_string("    KILITLI     ");
			 }
			 else{
				 zaman_2.reset = 1;
				 sistem = SIFRE_GIRIS_MENU;
				 lcd_clear();
			 }
		break;
		
		case KILIT_ARADA:
			if(kilitStatus == SURGU_ARADA){
				if(timer_toff(&zaman_2, 2000, &zaman_2)){
					lcd_setcursor(0,1);
					lcd_string("     KILIT      ");
					lcd_setcursor(0,2);
					lcd_string("     ARADA      ");
				}
				else{
					on_hall = 0;
					arka_hall = 1;
					zaman_2.reset = 1;
					lcd_clear();
					sistem = KILIT_ACIK_1;
				}
			}
		break;
		
		case ACILMA_YON_ARADA_HATA:
			kilit = ACILMA_YON_ARADA;
			if (timer_toff(&zaman_2, 2000, &zaman_2)){
				lcd_setcursor(0, 1);
				lcd_string("KILIT ACILIRKEN ");
				lcd_setcursor(0, 2);
				lcd_string("  HATA OLUSTU   ");
			}
			else{
				zaman_2.reset = 1;
				lcd_clear();
				sistem = ONARIM_UYARI;
			}
		break;
		
		case KILIT_YON_ARADA_HATA:
			kilit = KILIT_YON_ARADA;
			if (timer_toff(&zaman_2, 2000, &zaman_2)){
				lcd_setcursor(0, 1);
				lcd_string("KILIT KAPANIRKEN");
				lcd_setcursor(0, 2);
				lcd_string("   HATA OLUSTU  ");
			}
			else{
				zaman_2.reset = 1;
				lcd_clear();
				sistem = ONARIM_UYARI;
			}
		break;  	 
		
		case ONARIM_UYARI:
			if (timer_toff(&zaman_2, 2000, &zaman_2)){
				lcd_setcursor(0, 1);
				lcd_string("SERVIS MENUSUNE ");
				lcd_setcursor(0, 2);
				lcd_string("   GIDILIYOR    ");
			}
			else{
				lcd_clear();
				on_hall = 0;
				arka_hall = 0;
				zaman_2.reset = 1;
				zaman_3.reset = 1;
				zaman_4.reset = 1;
				sistem = KURTARMA;
			}
		break;
		
		case KURTARMA:
			on_hall = 0;
			arka_hall = 0;
			if (timer_toff(&zaman_2, 2000, &zaman_2)){
				lcd_setcursor(0, 1);
				lcd_string("1->AC   2->KAPAT");
				lcd_setcursor(0, 2);
				lcd_string("C -> IPTAL/RESET");
			}
			else{
				if(timer_toff(&zaman_4, 200, &zaman_4)){
					if(!(PIND & (1 << 2))){
						lcd_setcursor(0,2);
						lcd_string("  KILIT KAPALI  ");
					}
					else if(!(PIND & (1 << 3))){
						lcd_setcursor(0,2);
						lcd_string("  KILIT ACIK    ");
					}
					else if((PIND & (1 << 2)) && (PIND & (1 << 3))){
						lcd_setcursor(0,2);
						lcd_string("  KILIT ARADA   ");
					}
				}
				else{
					zaman_4.reset = 1;
				}
			}
				
			if(tus != 0){
				if(tus == '1'){
					if(kilit != KAPI_KAPANIYOR){
						if(kilit == KAPI_ACILIYOR) {
							kilit = KAPI_ACIK;
							lcd_setcursor(0,1);
							lcd_string("   DURDURULDU   ");
							} 
							else {
							kilit = KAPI_ACILIYOR;
							lcd_setcursor(0,1);
							lcd_string("   ACILIYOR...  ");
							}
						}
				}
				else if(tus == '2'){
					if(kilit != KAPI_ACILIYOR){
						if(kilit == KAPI_KAPANIYOR){
							kilit = KAPI_KAPALI;
							lcd_setcursor(0,1);
							lcd_string("   DURDURULDU   ");
							} 
							else {
							kilit = KAPI_KAPANIYOR;
							lcd_setcursor(0,1);
							lcd_string("  KAPANIYOR...  ");
							}
						}
				}
				else if(tus == 'C'){
					zaman_3.reset = 1;
					zaman_2.reset = 1;
					if(kilit == KAPI_KAPANIYOR) kilit = KAPI_KAPALI;
					else if(kilit == KAPI_ACILIYOR) kilit = KAPI_ACIK;
					
					if((kilitStatus == KAPI_KAPALI) || (!(PIND & (1 << 2)))){ 
						kilit = KAPI_KAPALI;
						sistem = KILIT_KAPALI;
						on_hall = 1;
						arka_hall = 0;
					}
					else if((kilitStatus == KAPI_ACIK) || (!(PIND & (1 << 3)))){
						kilit = KAPI_ACIK;
						sistem = KILIT_ACIK_1;
						arka_hall = 1;
						on_hall = 0;
					}
					else if(((PIND & (1 << 2)) && (PIND & (1 << 3))) || (kilitStatus == SURGU_ARADA)){
						sistem = KILIT_ARADA;
						on_hall = 0;
						arka_hall = 0;
					}
					lcd_clear();
				}
		}
		break;
		
		case STALL_HATA_KILIT:
			if (timer_toff(&zaman_2, 2000, &zaman_2)){
				lcd_setcursor(0, 1);
				lcd_string("ASIRI AKIM HATA ");
				lcd_setcursor(0, 2);
				lcd_string("MEKANIK ZORLANMA");
			}
			else{
				zaman_2.reset = 1;
				zaman_4.reset = 1;
				sistem = ONARIM_UYARI;
			}
		break;
		
		case YENI_SIFRE:
			if (timer_toff(&zaman_2, 2000, &zaman_2)){
				lcd_setcursor(0, 1);
				lcd_string("YENI SIFRE ICIN ");
				lcd_setcursor(0, 2);
				lcd_string("D TUSUNA BASINIZ");
			}
			else{
				zaman_2.reset = 1;
				sistem = KILIT_KAPALI;
				lcd_clear();
			}		
			if(tus == 'D'){
				zaman_2.reset = 1;
				sistem = ESKI_SIFRE;
				lcd_clear();
			}
		break;
		
		case SIFRE_GIRIS_MENU:
			if (timer_toff(&zaman_2, 2000, &zaman_2)){
				lcd_setcursor(0, 1);
				lcd_string("SIFRE GIRIS ICIN");
				lcd_setcursor(0, 2);
				lcd_string("C TUSUNA BASINIZ");
			}
			else{
				zaman_2.reset = 1;
				sistem = YENI_SIFRE;
				lcd_clear();
			}
			if(tus == 'C'){
				zaman_2.reset = 1;
				reset = 1;
				sistem = SIFRE_ISTE;
				lcd_clear();
			}			
		break;
		
		case ESKI_SIFRE:
			if(timer_toff(&zaman_2, 2000, &zaman_2)){
				lcd_setcursor(0, 1);
				lcd_string("  ESKI SIFREYI  ");
				lcd_setcursor(0, 2);
				lcd_string("    GIRINIZ     ");
			}
			else{
				sistem = SIFRE_KAR_BEL;
				zaman_2.reset = 1;
				reset = 1;
				lcd_clear();
			}
		break;
		
		case SIFRE_KAR_BEL:
			if(sifre_iste(tus, sifre, &reset)){
				if(sifre_karsilastir(sifre)){
					sistem = ESKI_SIFRE_DOGRU;
				}
				else{
					sistem = ESKI_SIFRE_YANLIS;
				}
			}
		break;
		
		case ESKI_SIFRE_DOGRU:
			if(timer_toff(&zaman_2, 2000, &zaman_2)){
				lcd_setcursor(0, 1);
				lcd_string("ESKI SIFRE DOGRU");
				lcd_setcursor(0, 2);
				lcd_string("YENI SIFRE GIRIN");
			}
			else{
				sistem = EEPROM_SIFRE_ISTE;
				zaman_2.reset = 1;
				reset = 1;
				lcd_clear();
			}
		break;
		
		case ESKI_SIFRE_YANLIS:
			if(timer_toff(&zaman_2, 2000, &zaman_2)){
				lcd_setcursor(0, 1);
				lcd_string("   ESKI SIFRE   ");
				lcd_setcursor(0, 2);
				lcd_string(" HATALI GIRILDI ");
			}
			else{
				sistem = SIFRE_GIRIS_MENU;
				zaman_2.reset = 1;
				reset = 1;
				lcd_clear();
			}
		break;
	}
}