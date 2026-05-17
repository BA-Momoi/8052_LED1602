#ifndef __LED1602_H__
#define __LED1602_H__

#include<8052.h>

#define LED1602_BKL_ON 0    //背光开
#define LED1602_BKL_OFF 1   //背光关

#define LED1602_DB P0   //D0-D7寄存器
#define LED_RES P2_6
#define LED_EN P2_7
#define LED_RW P2_5

void LED1602_Init();
void LED1602_Clear();

void LED1602_Write_cmd(unsigned char cmd);
void LED1602_Write_date(unsigned char date);

void LED1602_SetCursor(unsigned char x,unsigned char y);
void LED1602_Showchar(unsigned char xpos,unsigned char ypos,unsigned char xsz);
void LED1602_ShowStr(unsigned char xpos,unsigned char ypos,char *p);
void LED1602_ShowNum(unsigned char x,unsigned char y,unsigned int num);

void Delay_ms(unsigned int xms);
#endif

