#ifndef __LCD1602_I2C__
#define __LCD1602_I2C__
#include<stdint.h>

#define LCD_I2C_ADDR 0x27
#define LCD_BACKLIGHT_MASK 0x08

void LCD1602_Init();
void LCD1602_WriteCmd(uint8_t cmd);
void LCD1602_WriteData(uint8_t dat);
void LCD1602_WriteChar(char ch);
void LCD1602_WriteStr(char *str);
void LCD1602_SetCursor(uint8_t col,uint8_t row);
void LCD1602_Clear();
void LCD1602_ReturnHome();
#endif