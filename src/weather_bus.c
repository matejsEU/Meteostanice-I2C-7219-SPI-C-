#include "weather_bus.h"
#define SCL GPIO_PIN_2
#define SDA GPIO_PIN_3
static void delay_bus(void){ volatile uint8_t i; for(i=0;i<20;i++){} }
static void release(uint8_t p){GPIO_WriteHigh(GPIOD,p);}
static void low(uint8_t p){GPIO_WriteLow(GPIOD,p);}
static void start(void){release(SDA);release(SCL);delay_bus();low(SDA);delay_bus();low(SCL);}
static void stop(void){low(SDA);delay_bus();release(SCL);delay_bus();release(SDA);delay_bus();}
static uint8_t tx(uint8_t v){
 uint8_t i,ack;
 for(i=0;i<8;i++){if(v&128)release(SDA);else low(SDA);delay_bus();release(SCL);delay_bus();low(SCL);v<<=1;}
 release(SDA);delay_bus();release(SCL);delay_bus();ack=!GPIO_ReadInputPin(GPIOD,SDA);low(SCL);return ack;
}
static uint8_t rx(uint8_t ack){
 uint8_t i,v=0;release(SDA);
 for(i=0;i<8;i++){delay_bus();release(SCL);delay_bus();v=(v<<1)|(GPIO_ReadInputPin(GPIOD,SDA)!=0);low(SCL);}
 if(ack)low(SDA);else release(SDA);delay_bus();release(SCL);delay_bus();low(SCL);release(SDA);return v;
}
void weather_bus_init(void){GPIO_Init(GPIOD,SCL|SDA,GPIO_MODE_OUT_OD_HIZ_SLOW);release(SCL|SDA);}
uint8_t weather_write(uint8_t a,uint8_t reg,uint8_t v){uint8_t ok;start();ok=tx(a<<1)&&tx(reg)&&tx(v);stop();return ok;}
uint8_t weather_read(uint8_t a,uint8_t reg,uint8_t *d,uint8_t n){
 start();if(!tx(a<<1)||!tx(reg)){stop();return 0;}start();if(!tx((a<<1)|1)){stop();return 0;}
 while(n){*d++=rx(n>1);n--;}stop();return 1;
}
static void spi_byte(uint8_t v){while(!(SPI->SR&2)){} SPI->DR=v;while(!(SPI->SR&1)){} (void)SPI->DR;}
static void max_write(uint8_t reg,uint8_t v){GPIO_WriteLow(GPIOA,GPIO_PIN_3);spi_byte(reg);spi_byte(v);while(SPI->SR&128){} GPIO_WriteHigh(GPIOA,GPIO_PIN_3);}
void display_init(void){
 GPIO_Init(GPIOA,GPIO_PIN_3,GPIO_MODE_OUT_PP_HIGH_FAST);
 GPIO_Init(GPIOC,GPIO_PIN_5|GPIO_PIN_6,GPIO_MODE_OUT_PP_LOW_FAST);
 CLK_PeripheralClockConfig(CLK_PERIPHERAL_SPI,ENABLE);
 SPI_Init(SPI_FIRSTBIT_MSB,SPI_BAUDRATEPRESCALER_16,SPI_MODE_MASTER,SPI_CLOCKPOLARITY_LOW,SPI_CLOCKPHASE_1EDGE,SPI_DATADIRECTION_2LINES_FULLDUPLEX,SPI_NSS_SOFT,0);
 SPI->CR2|=1;SPI_Cmd(ENABLE);
 max_write(15,0);max_write(9,0x7f);max_write(10,3);max_write(11,7);max_write(12,1);
}
void display_number(int32_t v,uint8_t decimals,uint8_t label){
 uint8_t i,neg=v<0;uint32_t x=neg?-v:v;
 for(i=0;i<7;i++){uint8_t d=15;if(x||i<=decimals){d=x%10;x/=10;if(decimals&&i==decimals)d|=128;}else if(neg){d=10;neg=0;}max_write(i+1,d);}
 max_write(8,label);
}
