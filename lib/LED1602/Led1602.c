#include<8052.h>
#include"Led1602.h"
void Delay_ms(unsigned int xms){    //@11.0592MHZ
    unsigned int i,j;
    while(xms--){
        i = 15;
        j = 90;
        do{
            while(--j);
        }while(--i);
    }
}
/**********************************************************************************************************************************************************************
 * 函数名称:void LED1602_Write_cmd(unsigned char cmd)
 * 函数功能:写函数功能
 * 输入参数:cmd指令
 * 返回值:无
 ********************************************************************************************************************************************************************** 
 */
void LED1602_Write_cmd(unsigned char cmd){
    LED_RW=0;
    LED1602_DB=cmd;
    LED_RES=0;
    LED_EN=1;
    Delay_ms(10);
    LED_EN=0;
}
/********************************************************************************************************************************************************************* 
*函数名称:void LED1602_write_date(unsigned char date)
*函数功能:写数据函数
*输入参数:date数据
**********************************************************************************************************************************************************************
*/
void LED1602_Write_date(unsigned char date){
    LED_RW=0;
    LED1602_DB=date;
    LED_RES=1;
    LED_EN=1;
    Delay_ms(10);
    LED_EN=0;
}
/*********************************************************************************************************************************************************************
 * 函数名称:void LED1602_Init(void)
 * 函数功能:LED1602初始化
 * 输入参数:空
*/
void LED1602_Init() {
    Delay_ms(30);               // 等待 LCD 上电稳定
    LED1602_Write_cmd(0x38);   // 8位数据，2行，5x8点阵
    Delay_ms(5);
    LED1602_Write_cmd(0x0C);   // 显示开，光标关，不闪烁
    Delay_ms(2);
    LED1602_Write_cmd(0x06);   // 写入后地址自动加1，光标右移
    Delay_ms(2);
    LED1602_Write_cmd(0x01);   // 清屏
    Delay_ms(10);              // 清屏需要较长时间
}
/*********************************************************************************************************************************************************************
 * 函数名称: void LED1602_Clear(void)
 * 函数功能:LED1602清屏
 */
void LED1602_Clear(){
    LED1602_Write_cmd(0x01);
}
/*********************************************************************************************************************************************************************
 * 函数名称: void LED1602_SetCursor(unsigned char x,unsigned char y)
 * 函数功能:设置LED光标位置
 * 输入参数:x和y坐标
 */
void LED1602_SetCursor(unsigned char x,unsigned char y){
    unsigned char addr;
    if(y==0)
        addr=0x80+x;
    else
        addr=0xC0+x;
    LED1602_Write_cmd(addr);
}
/**********************************************************************************************************************************************************************
 * 函数名称: void LCD1602_ShowNum(unsigned char x,unsigned char y,unsigned int num)
 * 函数功能:指定位置显示数字
 * 输入参数:x,y和数字
 */
void LED1602_ShowNum(unsigned char x,unsigned char y,unsigned int num){
    unsigned int i,j,k,l,n;
    i=num/10000;
    j=(num-10000*i)/1000;
    k=(num-10000*i-1000*j)/100;
    l=(num-10000*i-1000*j-100*k)/10;
    n=num%10;
    LED1602_SetCursor(x,y);
    if(i!=0)LED1602_Write_date(i+0x30);
    if((i!=0)||(j!=0))LED1602_Write_date(j+0x30);
    if((i!=0)||(j!=0)||(k!=0))LED1602_Write_date(k+0x30);
    if((i!=0)||(j!=0)||(k!=0)||(l!=0))LED1602_Write_date(l+0x30);
    LED1602_Write_date(n+0x30);
}
/*********************************************************************************************************************************************************************
 * 函数名称:void LED1602_ShowChar(unsigned char xpos,unsigned char ypos,cahr xsz)
 * 函数功能:指定位置显示字符函数
 * 输入参数:xpos,ypos，xsz字符
 */
void LED1602_Showchar(unsigned char xpos,unsigned char ypos,unsigned char xsz){
    ypos%=2;
    if(ypos==0)
        LED1602_Write_cmd(0x80+xpos);
    else
        LED1602_Write_cmd(0x80+0x40+xpos);
    LED1602_Write_date(xsz);
}
/*********************************************************************************************************************************************************************
 * 函数名称:void LCD1602_ShowStr(unsigned char xpos,unsigned cahr ypos,char *p)
 * 函数功能:指定位置显示字符串函数
 * 输入参数:xpos,ypos,*p字符串
 */
void LED1602_ShowStr(unsigned char xpos,unsigned char ypos,char *p){
    if(ypos>1)return;
    while(*p!='\0'){
        LED1602_Showchar(xpos++,ypos,*p++);
        if(*p=='\n'){
            xpos=0;
            ypos+=1;
            p++;
        }
    }
}

        
    
