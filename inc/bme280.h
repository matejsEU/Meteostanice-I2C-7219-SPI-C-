#ifndef BME280_H
#define BME280_H
#include "stm8s.h"
uint8_t bme_init(void);
uint8_t bme_start(void);
uint8_t bme_measure(int32_t *t,uint32_t *p,uint32_t *h);
#endif
