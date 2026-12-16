#include "bme280.h"
#include "swi2c.h"
// Skolni I2C knihovna ocekava 7bitovou adresu posunutou o jeden bit doleva.
static uint8_t addr=(uint8_t)(0x76u << 1);
static uint16_t T1,P1;
static int16_t T2,T3,P2,P3,P4,P5,P6,P7,P8,P9,H2,H4,H5;
static uint8_t H1,H3;
static int8_t H6;
static uint16_t u16(uint8_t *d){return (uint16_t)d[0]|((uint16_t)d[1]<<8);}
static int16_t s12(uint16_t x){return (x&0x800)?(int16_t)(x|0xf000):(int16_t)x;}
uint8_t bme_init(void){
 uint8_t d[26],e[7],id;
 uint8_t ctrl_hum=1,config=0;
 // Pri opakovanem pokusu uvolni sbernici pomoci puvodni skolni knihovny.
 swi2c_init();
 (void)swi2c_recover();
 addr=(uint8_t)(0x76u << 1);
 if(swi2c_read_buf(addr,0xd0,&id,1)!=0||id!=0x60){
  addr=(uint8_t)(0x77u << 1);
  if(swi2c_read_buf(addr,0xd0,&id,1)!=0||id!=0x60)return 0;
 }
 if(swi2c_read_buf(addr,0x88,d,26)!=0||swi2c_read_buf(addr,0xe1,e,7)!=0)return 0;
 T1=u16(d);T2=u16(d+2);T3=u16(d+4);P1=u16(d+6);P2=u16(d+8);P3=u16(d+10);P4=u16(d+12);P5=u16(d+14);P6=u16(d+16);P7=u16(d+18);P8=u16(d+20);P9=u16(d+22);H1=d[25];
 H2=u16(e);H3=e[2];H4=s12(((uint16_t)e[3]<<4)|(e[4]&15));H5=s12(((uint16_t)e[5]<<4)|(e[4]>>4));H6=(int8_t)e[6];
 // Skolni swi2c vraci 0 pri uspechu; rozhrani bme_init vraci 1.
 return P1!=0&&swi2c_write_buf(addr,0xf2,&ctrl_hum,1)==0&&swi2c_write_buf(addr,0xf5,&config,1)==0;
}
uint8_t bme_start(void){
 uint8_t ctrl_meas=0x25;
 return swi2c_write_buf(addr,0xf4,&ctrl_meas,1)==0;
}
uint8_t bme_measure(int32_t *t,uint32_t *p,uint32_t *h){
 uint8_t d[8];int32_t at,ap,ah,a,b,f,v;uint32_t q;
 if(swi2c_read_buf(addr,0xf7,d,8)!=0)return 0;
 ap=((int32_t)d[0]<<12)|((int32_t)d[1]<<4)|(d[2]>>4);
 at=((int32_t)d[3]<<12)|((int32_t)d[4]<<4)|(d[5]>>4);
 ah=((int32_t)d[6]<<8)|d[7];
 a=(((at>>3)-((int32_t)T1<<1))*T2)>>11;
 b=(((((at>>4)-T1)*((at>>4)-T1))>>12)*T3)>>14;
 f=a+b;*t=(f*5+128)>>8;
 a=(f>>1)-64000;b=(((a>>2)*(a>>2))>>11)*P6;b+=a*P5*2;b=(b>>2)+(int32_t)P4*65536;
 a=(((P3*(((a>>2)*(a>>2))>>13))>>3)+((P2*a)>>1))>>18;
 a=((32768+a)*P1)>>15;if(!a)return 0;
 q=(uint32_t)((1048576-ap)-(b>>12))*3125UL;
 if(q<0x80000000UL)q=(q<<1)/(uint32_t)a;else q=(q/(uint32_t)a)*2;
 a=(P9*(int32_t)(((q>>3)*(q>>3))>>13))>>12;b=((int32_t)(q>>2)*P8)>>13;
 *p=q+((a+b+P7)>>4);
 v=f-76800;
 v=(((((ah<<14)-(int32_t)H4*1048576-(int32_t)H5*v)+16384)>>15)*(((((((v*H6)>>10)*(((v*H3)>>11)+32768))>>10)+2097152)*H2+8192)>>14));
 v-=(((((v>>15)*(v>>15))>>7)*H1)>>4);
 if(v<0)v=0;if(v>419430400L)v=419430400L;
 *h=((uint32_t)(v>>12)*100UL)/1024UL;
 return 1;
}
