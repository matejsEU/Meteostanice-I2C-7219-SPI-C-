#include "hwspi.h"

// Hardwarová SPI: PC5 SCK, PC6 MOSI, PA3 LOAD.
static void spi_byte(uint8_t data)
{
    while (SPI_GetFlagStatus(SPI_FLAG_TXE) == RESET) {}
    SPI_SendData(data);
    while (SPI_GetFlagStatus(SPI_FLAG_RXNE) == RESET) {}
    (void)SPI_ReceiveData();
}

void hwspi_init(void)
{
    GPIO_Init(GPIOA, GPIO_PIN_3, GPIO_MODE_OUT_PP_HIGH_FAST);
    GPIO_Init(GPIOC, GPIO_PIN_5 | GPIO_PIN_6, GPIO_MODE_OUT_PP_LOW_FAST);
    CLK_PeripheralClockConfig(CLK_PERIPHERAL_SPI, ENABLE);
    SPI_Init(SPI_FIRSTBIT_MSB, SPI_BAUDRATEPRESCALER_16,
             SPI_MODE_MASTER, SPI_CLOCKPOLARITY_LOW, SPI_CLOCKPHASE_1EDGE,
             SPI_DATADIRECTION_2LINES_FULLDUPLEX, SPI_NSS_SOFT, 0);
    SPI->CR2 |= 1; // interní NSS = 1
    SPI_Cmd(ENABLE);
}

void hwspi_tx2x8(uint8_t address, uint8_t data)
{
    GPIO_WriteLow(GPIOA, GPIO_PIN_3);
    spi_byte(address);
    spi_byte(data);
    while (SPI_GetFlagStatus(SPI_FLAG_BSY) != RESET) {}
    GPIO_WriteHigh(GPIOA, GPIO_PIN_3);
}
