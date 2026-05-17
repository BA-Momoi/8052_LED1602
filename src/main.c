#include<8052.h>
#include"Led1602.h"

void main() {
    Delay_ms(100);
    LED1602_Init();
    LED1602_SetCursor(0, 0);
    LED1602_Write_date('A'); //error
}