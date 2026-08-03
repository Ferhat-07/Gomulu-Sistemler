#ifndef HALLEFFECT_H
#define HALLEFFECT_H

typedef enum{
		SURGU_ARADA = 0,
		KAPI_KAPALI = 1, 
		KAPI_ACILIYOR = 2,
		KAPI_ACIK = 3,
		KAPI_KAPANIYOR = 4,
		HATA_STALL = 5,
		KILIT_YON_ARADA = 6,
		ACILMA_YON_ARADA = 7
	}kilitDurum;


extern kilitDurum kilit;
extern kilitDurum kilitStatus;
extern volatile unsigned char on_hall;
extern volatile unsigned char arka_hall;

void sensor_input_init(void);
void kilit_durum(void);
void ilk_konum(void);

#endif