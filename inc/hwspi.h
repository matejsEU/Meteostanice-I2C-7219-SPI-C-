#ifndef HWSPI_H
#define HWSPI_H
#include "stm8s.h"
void hwspi_init(void);
void hwspi_tx2x8(uint8_t address,uint8_t data);
#endif
