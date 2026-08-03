
#define VDATA  PB3
#define VCLOCK PB4
#define VLATCH PB5
#define ADATA  PB6
#define ACLOCK PB7
#define ALATCH PD7

void shiftOutV(uint8_t data);
void shiftOutA(uint8_t data);