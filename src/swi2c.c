#include "swi2c.h"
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
void swi2c_init(void){GPIO_Init(GPIOD,SCL|SDA,GPIO_MODE_OUT_OD_HIZ_SLOW);release(SCL|SDA);}
uint8_t swi2c_write_reg(uint8_t a,uint8_t reg,uint8_t v){uint8_t ok;start();ok=tx(a<<1)&&tx(reg)&&tx(v);stop();return ok;}
uint8_t swi2c_read_regs(uint8_t a,uint8_t reg,uint8_t *d,uint8_t n){
 start();if(!tx(a<<1)||!tx(reg)){stop();return 0;}start();if(!tx((a<<1)|1)){stop();return 0;}
 while(n){*d++=rx(n>1);n--;}stop();return 1;
}
