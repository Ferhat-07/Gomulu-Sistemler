#ifndef MENU_H
#define MENU_H

typedef  enum{
	EEPROM_KONTROL = 0,
	EEPROM_SIFRE_ISTE = 1,
	SIFRE_KAYDEDILDI = 2,
	SIFRE_ISTE = 3,
	SIFRE_KARSILASTIR = 4,
	SIFRE_DOGRU = 5,			//KILIT AÇILIYOR ÝLE AYNI
	SIFRE_YANLIS = 6,
	KILIT_ACILIYOR = 7,
	KILIT_ACIK_1 = 8,
	KILIT_ACIK_2 = 9,
	KILIT_KAPANIYOR = 10,
	KILIT_KAPALI = 11,
	KILIT_ARADA = 12,
	STALL_HATA_KILIT = 13,
	KILIT_YON_ARADA_HATA = 14,
	ACILMA_YON_ARADA_HATA = 15,
	ONARIM_UYARI = 16,
	KURTARMA = 17,
	YENI_SIFRE = 18,
	SIFRE_GIRIS_MENU = 19,
	SIFRE_KAR_BEL = 20,
	ESKI_SIFRE = 21,
	ESKI_SIFRE_DOGRU = 22,
	ESKI_SIFRE_YANLIS = 23,
}sistemKontrol;


extern uint8_t sifre[4];
extern uint8_t reset;
extern sistemKontrol sistem;
extern volatile uint8_t anlik_deger;

//void ekranGoster(sistemModu *);
void acilisEkran(void);
uint8_t kontrol_eeprom(void);
void keypad_oku(volatile uint8_t *, uint8_t);
uint8_t sifre_iste(uint8_t, uint8_t *, uint8_t *);
void eeprom_yaz(uint8_t *);
uint8_t sifre_karsilastir(uint8_t *ptrGirSifre);
void ekran_mesaj(void);
void sistem_kontrol(uint8_t);

#endif