#ifndef WEATHER_BUS_H
#define WEATHER_BUS_H
#include "stm8s.h"
void weather_bus_init(void);
uint8_t weather_write(uint8_t addr,uint8_t reg,uint8_t value);
uint8_t weather_read(uint8_t addr,uint8_t reg,uint8_t *data,uint8_t n);
void display_init(void);
void display_number(int32_t value,uint8_t decimals,uint8_t label);
#endif
