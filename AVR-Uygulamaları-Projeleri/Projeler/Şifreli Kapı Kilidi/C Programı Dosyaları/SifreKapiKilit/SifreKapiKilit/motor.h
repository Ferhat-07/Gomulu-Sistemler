#ifndef MOTOR_H
#define MOTOR_H

typedef enum{
	CW = 0,
	CCW = 1
}motorYon;

typedef enum{
	KALKIS = 0,
	DURUS = 1,
	RAMPA_SIFIRLA = 2	
}motorRampa;

int16_t guncel_pwm;
extern motorRampa rampa;
extern motorYon yon;
	
void motor_init(void);
void motor_cw(unsigned char);
void motor_ccw(unsigned char);
void motor_stop(void);
void m_rampa(motorYon, motorRampa, uint8_t);
void motor_kontrol(void);
#endif