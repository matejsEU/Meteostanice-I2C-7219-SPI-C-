#ifndef WEATHER_SWI2C_H
#define WEATHER_SWI2C_H
#include "stm8s.h"
void swi2c_init(void);
uint8_t swi2c_write_reg(uint8_t addr,uint8_t reg,uint8_t value);
uint8_t swi2c_read_regs(uint8_t addr,uint8_t reg,uint8_t *data,uint8_t n);
#endif
