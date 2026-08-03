
#include "hc595.h"

void shiftOutV(uint8_t data)
{
    for (int i = 7; i >= 0; i--)
    {
        if (data & (1 << i))
            PORTB |=  (1 << VDATA);
        else
            PORTB &= ~(1 << VDATA);

        PORTB |=  (1 << VCLOCK);
        PORTB &= ~(1 << VCLOCK);
    }

    PORTB |=  (1 << VLATCH);   // çıkışları güncelle
    PORTB &= ~(1 << VLATCH);
}

void shiftOutA(uint8_t data)
{
	for (int i = 7; i >= 0; i--)
	{
		if (data & (1 << i))
		PORTB |=  (1 << ADATA);
		else
		PORTB &= ~(1 << ADATA);

		PORTB |=  (1 << ACLOCK);
		PORTB &= ~(1 << ACLOCK);
	}

	PORTD |=  (1 << ALATCH);   // çıkışları güncelle
	PORTD &= ~(1 << ALATCH);
}
