#include<8052.h>
#include<stdint.h>
#include"i2c.h"
#include"Delay.h"
/*
@i2c初始化引脚
*/
void I2cInit(){
    SCL=1;
    SDA=1;
}
/*
@i2c起始信号
*/
void I2cStart(){
    Delay_us(10);
    SDA=0;
    Delay_us(10);
    SCL=0;
    Delay_us(10);
}
/*
@i2c结束信号
*/
void I2cStop(){
    SDA=0;
    SCL=1;
    Delay_us(10);
    SDA=1;
    Delay_us(10);
}
/*
@发送一个字节
*/
uint8_t I2cSendByte(uint8_t date){
    for(uint8_t i=0;i<8;i++){
        SDA=(date&0x80)?1:0;
        date<<=1;
        Delay_us(5);
        SCL=1;
        Delay_us(5);
        SCL=0;
        Delay_us(5);
    }
    SDA=1;
    Delay_us(5);
    SCL=1;
    Delay_us(10);
    uint8_t ack=SDA;
    return ack;
}
/*
@接收一个字节
*/
uint8_t I2cReadByte(uint8_t ack){
    uint8_t received=0;
    SDA=1;
    for(uint8_t i=0;i<8;i++){
        received<<=1;
        SCL=1;
        Delay_us(5);
        if(SDA)
            received|=0x01;
        SCL=0;
        Delay_us(5);
    }
    SDA=(ack)?1:0;
    Delay_us(5);
    SCL=1;
    Delay_us(5);
    SCL=0;
    Delay_us(5);
    return received;
}
/*
@主设备一次完整发送
*/
uint8_t I2cWrite(uint8_t dev_addr,uint8_t *data,uint8_t len){
    I2cStart();
    if(I2cSendByte(dev_addr<<1|0)){
        I2cStop();
        return 1;//地址错误
    }
    for(uint8_t i=0;i<len;i++){
        if(I2cSendByte(data[i])){
            I2cStop();
            return 1;//发送失败
        }
    }
    I2cStop();
    return 0;
}