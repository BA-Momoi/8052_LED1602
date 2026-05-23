#include"LCD1602_I2C.h"
#include<stdint.h>
#include"i2c.h"
#include"Delay.h"
static void I2C_WriteByte(uint8_t dat) {
    I2cStart();
    I2cSendByte(LCD_I2C_ADDR << 1 | 0);  // 写地址
    I2cSendByte(dat);
    I2cStop();
}
static void LCD_Send(uint8_t value, uint8_t rs) {
    uint8_t high, low;
    
    // 高4位 + RS + 背光 + EN=0（先不发脉冲）
    high = (value & 0xF0) | rs | LCD_BACKLIGHT_MASK;
    low  = ((value << 4) & 0xF0) | rs | LCD_BACKLIGHT_MASK;
    
    // 发送高4位，并产生 EN 高脉冲
    I2C_WriteByte(high | 0x04);   // EN = 1
    Delay_us(2);
    I2C_WriteByte(high & ~0x04);  // EN = 0
    Delay_us(2);
    
    // 发送低4位，同样产生 EN 脉冲
    I2C_WriteByte(low | 0x04);    // EN = 1
    Delay_us(2);
    I2C_WriteByte(low & ~0x04);   // EN = 0
    Delay_us(50);                 // 等待指令执行
}
void LCD1602_WriteCmd(uint8_t cmd) {
    LCD_Send(cmd, 0);
}
void LCD1602_WriteData(uint8_t dat) {
    LCD_Send(dat, 1);
}
void LCD1602_Init(){
        // 等待 LCD 上电稳定
    Delay_ms(50);
    
    // 4-bit 初始化序列（必须严格按照 HD44780 要求）
    LCD_Send(0x30, 0);  // 第一次 8-bit 模式指令
    Delay_ms(5);
    LCD_Send(0x30, 0);  // 第二次
    Delay_us(100);
    LCD_Send(0x30, 0);  // 第三次
    Delay_us(100);
    LCD_Send(0x20, 0);  // 切换到 4-bit 模式
    
    // 此后所有命令必须用 4-bit 发送
    LCD1602_WriteCmd(0x28);   // 2行，5x7点阵
    LCD1602_WriteCmd(0x0C);   // 显示开，光标关
    LCD1602_WriteCmd(0x06);   // 输入模式：光标右移
    LCD1602_WriteCmd(0x01);   // 清屏
    Delay_ms(2);
}
void LCD1602_Clear(void) {
    LCD1602_WriteCmd(0x01);
    Delay_ms(2);
}

void LCD1602_ReturnHome(void) {
    LCD1602_WriteCmd(0x02);
    Delay_ms(2);
}

void LCD1602_SetCursor(uint8_t col, uint8_t row) {
    uint8_t addr;
    if (row == 0)
        addr = 0x00 + col;
    else
        addr = 0x40 + col;
    LCD1602_WriteCmd(0x80 | addr);
}

void LCD1602_WriteChar(char ch) {
    LCD1602_WriteData((uint8_t)ch);
}

void LCD1602_WriteStr(char *str) {
    while (*str) {
        LCD1602_WriteChar(*str++);
    }
}