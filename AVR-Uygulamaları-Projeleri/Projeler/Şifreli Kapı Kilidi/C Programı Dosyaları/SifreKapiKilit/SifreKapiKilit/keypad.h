#ifndef KEYPAD_H
#define KEYPAD_H

void keypad_init(void);
uint8_t keyscan(void);
uint8_t debounce_keypad(uint8_t, uint8_t);


#endif