/*****************************************
*        M24C08                          *
author:owen
time :2024.6.15
*                                        *
*****************************************/


#include <SN8F5708.H>
#include <stdio.h>
#include "M24C16.h"
#include "delay.h"

#define M24C08_READ_ADDR 0xa1
#define M24C08_WRITE_ADDR 0xa0

#define FLOAT_BYTE_NUM 4


#define DEBUG_LCD 0
sbit SCL = P1 ^ 4;
sbit SDA = P1 ^ 5;

uint8_t buffer_write[8] = {0x12,0x31,0x42,0x54,0x11,0x20,0x16,0x51};
uint8_t buffer_read[8];
uint8_t Float_split[4];



void iic_init(void)
{
	//SDA,SCL输出
	P1UR &= ~(3 << 4);
	P1M |= 3 << 4;
	
	P1 |= 1 << 5;//SDA拉高
}

void SDAOUT(void)
{
	P1UR &= ~(1 << 5);
	P1M |= 1 << 5;
}
void SDAIN(void)
{
	P1UR |= 1 << 5;
	P1M &= ~(1 << 5);
}
void IIC_start(void)
{
	SDAOUT();
	SDA = 1;
	_nop_();
	
	SCL = 1;
	delay_us2(1);
	
	SDA = 0;
	delay_us2(1);
	
	SCL = 0;
	delay_us2(1);
}

void IIC_stop(void)
{
	SDAOUT();
	
	SDA = 0;
	_nop_();
	
	SCL = 1;
	delay_us2(1);
	
	SDA = 1;
	delay_us2(1);
	
}

//void IIC_ack(void)
//{
//	SDAOUT();
//	
//	SDA = 0;
//	delay_us2(1);
//	
//	SCL = 1;
//	delay_us2(1);
//	
//	SCL = 0;
//	delay_us2(1);
//	
//	SDA = 1;
//	delay_us2(1);
//}

//void IIC_nack(void)
//{
//	SDAOUT();
//	
//	SDA = 1;
//	delay_us2(1);
//	
//	SCL = 1;
//	delay_us2(1);
//	 
//	SCL = 0;
//	delay_us2(1);
//}

void cack(void)
{
	uint8_t i;
	
	SDAIN();
	SDA = 1;
	delay_us(5);
	
	SCL = 1;
	delay_us(5);
	
	for(i=0;i<50;i++)
	{
		if(!SDA)break;
		delay_us(5);
	}
	SCL = 0;
	delay_us(5);
	SDAOUT();
}

uint8_t iic_read_byte(void)
{
	uint8_t i, dat = 0;
	
	SDA = 1;
	SDAIN();
	for(i = 0; i < 8; i++)
	{
		dat <<= 1;
		SCL = 1;
		delay_us2(1);
		
		if(SDA)
		{
			dat = dat | 0x01;
		}
		else dat = dat & 0xFE;
		SCL = 0;
		delay_us2(1);
	}
	SDAOUT();
	
	return dat;
}
void iic_write_byte(uint8_t dat)
{
	uint8_t i;
	SDAOUT();
	for(i = 0; i < 8; i++)
	{
		if(dat & 0x80)SDA = 1;
		else SDA = 0;	
		delay_us2(1);
		
		SCL = 1;
		delay_us2(1);
		
		SCL = 0;
		delay_us2(1);
		dat <<= 1;
	}
	cack();
}

/*
函数功能：写一个字节
函数参数：
        uint16_t addr 数据的位置（0-1023）
        uint8_t  indata 数据范围（0-255）
*/

//void writeoneByte(uint16_t addr,uint8_t indata)
//{
//	uint8_t read_device_addr = M24C08_READ_ADDR;
//	uint8_t write_device_addr = M24C08_WRITE_ADDR;
//	if(addr < 256*1)//第一个块
//	{
//		write_device_addr |= 0x0<<1;
//		read_device_addr |= 0x0<<1;
//	}
//	else if(addr < 256*2)//第二个块
//	{
//		write_device_addr |= 0x1<<1;
//		read_device_addr |= 0x1<<1;
//	}
//	else if(addr < 256*3)//第三个块
//	{
//		write_device_addr |= 0x2<<1;
//		read_device_addr |= 0x2<<1;
//	}
//	else if(addr < 256*4)//第四个块
//	{
//		write_device_addr |= 0x3<<1;
//		read_device_addr |= 0x3<<1;
//	}
//	addr = addr % 256;//得到地址范围
//	
//	IIC_start();
//	iic_write_byte(write_device_addr);//发送设备的地址
//	iic_write_byte(addr);//数据存放的地址
//	iic_write_byte(indata);//发送将要存放的数据
//	IIC_stop();
////	delay_us(10000);//等待写
//	delay_ms(10);
//}

/*
函数功能：读一个字节
函数参数：uint16_t addr 数据的位置(0-1023)
返回值：读到的数据
*/
uint8_t readoneByte(uint16_t addr)
{
	uint8_t out_data=0;
	uint8_t read_device_addr=M24C08_READ_ADDR;
	uint8_t write_device_addr=M24C08_WRITE_ADDR;
	if(addr<256*1) //第一个块
	{
			write_device_addr|=0x0<<1;
			read_device_addr|=0x0<<1;
	}
	else if(addr<256*2) //第二个块
	{
			write_device_addr|=0x1<<1;
			read_device_addr|=0x1<<1;
	}
	else if(addr<256*3) //第三个块
	{
			write_device_addr|=0x2<<1;
			read_device_addr|=0x2<<1;
	}
	else if(addr<256*4) //第四个块
	{
			write_device_addr|=0x3<<1;
			read_device_addr|=0x3<<1;
	}
	addr=addr%256;
	
	IIC_start();
	iic_write_byte(write_device_addr);//发送设备地址
	iic_write_byte(addr);//发送将要读取数据的地址
	IIC_start();
	iic_write_byte(read_device_addr);//发送设备地址
//	out_data = iic_read_byte(0);//读取数据
	out_data = iic_read_byte();//读取数据
	IIC_stop();
	
	return out_data;
}

/*
函数功能：从指定位置读取指定长度的数据
函数参数：
uint16_t addr 数据的位置（0-1023）
uint16_t len  读取的长度
uint8_t *buffer 存放读取的数据

返回值：读到的数据
*/
//void readByte(uint16_t addr,uint16_t len,uint8_t *buffer)
//{
//	uint16_t i = 0;
//	uint8_t read_device_addr=M24C08_READ_ADDR;
//	uint8_t write_device_addr=M24C08_WRITE_ADDR;
//	if(addr<256*1) //第一个块
//	{
//		write_device_addr|=0x0<<1;
//		read_device_addr|=0x0<<1;
//	}
//	else if(addr<256*2) //第二个块
//	{
//		write_device_addr|=0x1<<1;
//		read_device_addr|=0x1<<1;
//	}
//	else if(addr<256*3) //第三个块
//	{
//		write_device_addr|=0x2<<1;
//		read_device_addr|=0x2<<1;
//	}
//	else if(addr<256*4) //第四个块
//	{
//		write_device_addr|=0x3<<1;
//		read_device_addr|=0x3<<1;
//	}
//	
//	IIC_start();
//	iic_write_byte(write_device_addr);
//	iic_write_byte(addr);
//	IIC_start();
//	iic_write_byte(read_device_addr);
//	
//	for(i=0;i<len;i++)
//	{
////		if(i == len - 1)buffer[i] = iic_read_byte(0);
////		else buffer[i] = iic_read_byte(1); 
//		buffer[i] = iic_read_byte();
//	}
//	IIC_stop();
//}
void readByte(uint16_t addr,uint16_t len,uint8_t *buffer)
{
	uint16_t i = 0;
	uint8_t read_device_addr=M24C08_READ_ADDR;
	uint8_t write_device_addr=M24C08_WRITE_ADDR;
	if(addr<256*1) //第一个块
	{
		write_device_addr|=0x0<<1;
		read_device_addr|=0x0<<1;
	}
	else if(addr<256*2) //第二个块
	{
		write_device_addr|=0x1<<1;
		read_device_addr|=0x1<<1;
	}
	else if(addr<256*3) //第三个块
	{
		write_device_addr|=0x2<<1;
		read_device_addr|=0x2<<1;
	}
	else if(addr<256*4) //第四个块
	{
		write_device_addr|=0x3<<1;
		read_device_addr|=0x3<<1;
	}
	EAL = 0;
	for(i=0;i<len;i++)
	{
		buffer[i] = readoneByte(addr);
		addr += 1;
	}
	EAL = 1;
	IIC_stop();
	delay_ms(1);
}

/*
函数功能：M24C08页写函数
函数参数：
uint16_t addr 写入的位置（0-1023）
uint16_t len 写入的长度（每页16字节）
uint16_t *buffer 存放读取的数据
*/
void M24C08_pagewrite(uint16_t addr, uint16_t len,uint8_t *buffer)
{
	uint16_t i=0;
	uint8_t read_device_addr=M24C08_READ_ADDR;
	uint8_t write_device_addr=M24C08_WRITE_ADDR;
	if(addr<256*1) //第一个块
	{
		write_device_addr|=0x0<<1;
		read_device_addr|=0x0<<1;
	}
	else if(addr<256*2) //第二个块
	{
		write_device_addr|=0x1<<1;
		read_device_addr|=0x1<<1;
	}
	else if(addr<256*3) //第三个块
	{
		write_device_addr|=0x2<<1;
		read_device_addr|=0x2<<1;
	}
	else if(addr<256*4) //第四个块
	{
		write_device_addr|=0x3<<1;
		read_device_addr|=0x3<<1;
	}
	addr=addr%256; //得到地址范围
	EAL = 0;
	IIC_start();
	iic_write_byte(write_device_addr);//发送设备地址
	iic_write_byte(addr);//数据存放的地址
	for(i=0;i<len;i++)
	{
		iic_write_byte(buffer[i]);//发送将要存放的数据
	}
	IIC_stop();
	EAL = 1;
	delay_ms(10);//等待写
}

/*
函数功能：从指定位置写入指定长度的数据
函数参数：
uint16_t addr  写入的地址
uint16_t len   写入的长度
uint8_t *buffer 存放即将写入的数据
*/
//void M24C08_writeByte(uint16_t addr,uint16_t len,uint8_t *buffer)
//{
//	uint8_t page_byte = 16 - addr%16;//得到当前页剩余的字节数量
//	if(page_byte > len) //判断当前页剩余的字节空间是否够写
//	{
//		page_byte = len;//表示一次性可以写完
//	}
//	while(1)
//	{
//		M24C08_pagewrite(addr,page_byte,buffer);//写一页
//		if(page_byte == len)break;//写完了
//		buffer += page_byte;//指针偏移
//		addr += page_byte;//地址偏移
//		len -= page_byte;//得到剩余没有写完的长度
//		if(len > 16)page_byte = 16;
//		else page_byte = len; //一次可以写完
//	}
//}


/*
函数功能：向指定地址写入1个浮点数
*/
void write_float_data(uint16_t addr,float in_dat)
{
	uint8_t i = 0,a = 0;
	float_data data1;
	data1.dat = in_dat;
		
	M24C08_pagewrite(addr + i,4,data1.byte);
}

/*
函数功能：向指定地址读取1个浮点数
*/
float read_float_data(uint16_t addr)
{
	uint8_t i = 0;
	float_data data2;
	readByte(addr,4,data2.byte);
return data2.dat;
}


//#if DEBUG_LCD

//uint16_t write_addr = 0,read_addr = 0,n=0;
//float playback_data[10];

//int main()
//{
//	float data2,data3,data4,data5,A_realdata = 0;
//	uint8_t outdata = 0,i,in_addr = 0;
//	WDTR = 0x5A; 
//	iic_init();
//	A_realdata = 3.333;
//	while(1)
//	{
//		write_float_data(write_addr,A_realdata);
//		write_addr += 4;
//		if(write_addr == 40) 
//		{
//				write_addr = 0;
////				record_flag = 0;  //写入完毕，退出录制功能
//		}
//		
//		playback_data[n] = read_float_data(read_addr);
//		read_addr += 4;
//		n+=1;
//		if(read_addr == 40)   //共写入240个float型数据
//		{
//				read_addr = 0;
//			n=0;
//		}
//			
//	}
//}

//#endif