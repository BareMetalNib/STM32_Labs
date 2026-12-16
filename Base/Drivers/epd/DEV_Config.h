/* STM32F767 version of the Waveshare DEV_Config layer (pins from CubeMX, main.h). */
#ifndef DEV_CONFIG_H
#define DEV_CONFIG_H

#include <stdint.h>

#define UBYTE   uint8_t
#define UWORD   uint16_t
#define UDOUBLE uint32_t

#define Debug(...) ((void)0)

enum { EPD_RST_PIN, EPD_DC_PIN, EPD_CS_PIN, EPD_BUSY_PIN };

void DEV_Digital_Write(UWORD pin, UBYTE value);
UBYTE DEV_Digital_Read(UWORD pin);
void DEV_SPI_WriteByte(UBYTE value);
void DEV_Delay_ms(UDOUBLE ms);
void DEV_Fail(void);

#endif
