#include<8052.h>
#include"Led1602_test.h"

void main() {
    P2_0=0;
    P2_1=1;
    LCD_Init();
    LCD_ShowString(1,1,"HELLO");
    while(1);
}