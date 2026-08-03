#ifndef TIME_H
#define TIME_H

struct timer_hafiza{
	uint16_t last_time;
	uint8_t reset;
};

extern struct timer_hafiza zaman_1;
extern struct timer_hafiza zaman_2;
extern struct timer_hafiza zaman_3;
extern struct timer_hafiza zaman_4;
extern struct timer_hafiza zaman_5;
extern volatile uint16_t systick;
void timer_init(void);
uint8_t timer_ton(struct timer_hafiza *t, uint16_t zaman, struct timer_hafiza *reset);
uint8_t timer_toff(struct timer_hafiza *t, uint16_t zaman, struct timer_hafiza *reset);

#endif