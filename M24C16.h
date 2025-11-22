#ifndef	__M24C16_H__
#define __M24C16_H__
#include <SN8F5708.h>
#define uint8_t unsigned char 
#define uint16_t unsigned int 

#define FLOAT_BYTE_NUM 4  //float类型占用字节数

//typedef union
//{
//	float value;
//	uint8_t byte[FLOAT_BYTE_NUM];
//	
//}storFloatData;


typedef union
{
	uint8_t byte[4];
	float dat;
}float_data;


void iic_init(void);
void IIC_start(void);
void IIC_stop(void);
void IIC_ack(void);
void cack(void);
void SDA_OUT(void);
void SDA_IN(void);
void IIC_nack(void);
//static uint8_t iic_write_byte(uint8_t byte);
//uint8_t iic_read_byte(uint8_t ack);
void iic_write_byte(uint8_t dat);
uint8_t iic_read_byte(void);
void writeoneByte(uint16_t addr,uint8_t indata);
uint8_t readoneByte(uint16_t addr);
void readByte(uint16_t addr,uint16_t len,uint8_t *buffer);
void M24C08_pagewrite(uint16_t addr, uint16_t len,uint8_t *buffer);
void M24C08_writeByte(uint16_t addr,uint16_t len,uint8_t *buffer);
float read_float_data(uint16_t addr);
void write_float_data(uint16_t addr,float in_dat);
#endif