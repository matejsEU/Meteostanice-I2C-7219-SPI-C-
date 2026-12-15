#include <stm8s.h>
#include "main.h"
#include "milis.h"
#include "weather_bus.h"
#include "bme280.h"

void init(void)
{
    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);
    init_milis();
    GPIOINIT(LED, GPIO_MODE_OUT_PP_LOW_SLOW);
    weather_bus_init();
    display_init();
}

int main(void)
{
    uint32_t time, page_time, pressure=0, humidity=0;
    int32_t temperature=0;
    uint8_t state=0, page=0, valid=0;
    init();
    time=milis();
    page_time=time;
    while(1){
        if(state==0 && milis()-time>=2000){
            if(bme_init() && bme_start())state=1;
            else {valid=0;display_number(0,0,0x79);}
            time=milis();
        }
        if(state==1 && milis()-time>=50){
            valid=bme_measure(&temperature,&pressure,&humidity);
            if(valid)REVERSE(LED);
            else display_number(0,0,0x79);
            state=0;
            time=milis();
        }
        if(valid && milis()-page_time>=2000){
            if(page==0)display_number(temperature,2,0x39);
            if(page==1)display_number(pressure,2,0x73);
            if(page==2)display_number(humidity,2,0x76);
            page=(page+1)%3;
            page_time=milis();
        }
    }
}
#include "__assert__.h"
