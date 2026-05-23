#include<stdint.h>
#ifndef __I2C_H__
#define __I2C_H__
#define SCL P0_0
#define SDA P0_1
void I2cStart();//i2c通讯开始
void I2cStop();//i2c通讯结束
uint8_t I2cSendByte(uint8_t date);//发送一个字节，返回是否答应(1=no,0=yes)
uint8_t I2cReadByte(uint8_t ack);//接收一个字节，返回0答应1非答应
void I2cInit();//i2x初始化
uint8_t I2cWrite(uint8_t dev_addr,uint8_t *data,uint8_t len);//I2c完整主机发送事物
#endif


