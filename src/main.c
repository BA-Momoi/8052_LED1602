#include<8052.h>
#include"LCD1602_I2C.h"

void main() {
    LCD1602_Init();
    LCD1602_WriteStr("HELLO");
    while(1){
        
    }
}