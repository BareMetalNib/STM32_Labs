#include "DEV_Config.h"
#include "main.h"

extern SPI_HandleTypeDef hspi1;

static const struct { GPIO_TypeDef *port; uint16_t pin; } pins[] = {
  [EPD_RST_PIN]  = { EPD_RST_GPIO_Port,  EPD_RST_Pin  },
  [EPD_DC_PIN]   = { EPD_DC_GPIO_Port,   EPD_DC_Pin   },
  [EPD_CS_PIN]   = { EPD_CS_GPIO_Port,   EPD_CS_Pin   },
  [EPD_BUSY_PIN] = { EPD_BUSY_GPIO_Port, EPD_BUSY_Pin },
};

void DEV_Digital_Write(UWORD pin, UBYTE value)
{
  HAL_GPIO_WritePin(pins[pin].port, pins[pin].pin, value ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

UBYTE DEV_Digital_Read(UWORD pin)
{
  return HAL_GPIO_ReadPin(pins[pin].port, pins[pin].pin) == GPIO_PIN_SET;
}

void DEV_SPI_WriteByte(UBYTE value)
{
  if (HAL_SPI_Transmit(&hspi1, &value, 1, 100) != HAL_OK)
    DEV_Fail();
}

void DEV_Delay_ms(UDOUBLE ms)
{
  HAL_Delay(ms);
}

/* Stop here on any error: red LED on, RST Low (which also cuts panel power). */
void DEV_Fail(void)
{
  DEV_Digital_Write(EPD_RST_PIN, 0);
  HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, GPIO_PIN_SET);
  while (1) { }
}
