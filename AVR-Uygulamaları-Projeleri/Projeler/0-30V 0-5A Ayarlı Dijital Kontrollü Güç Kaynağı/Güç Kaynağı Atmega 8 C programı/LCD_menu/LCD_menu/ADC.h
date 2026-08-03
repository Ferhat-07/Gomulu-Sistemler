#define ADC_VREF_EXTERNAL 0x00
#define ADC_VREF_AVCC 0x40	
#define ADC_VREF_INTERNAL 0xC0
#define ADC_PORT DDRC

#define PSCALER32 0x05 //4 MHz XTAL de 125kHz ADC frekansý
void ADC_init(uint8_t);
uint16_t ADC_read(uint8_t);