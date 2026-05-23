#include<Delay.h>
void _nop_(void) {
    __asm
        nop
    __endasm;
}
void Delay_us(unsigned int xus){
    while(xus--)
        _nop_();
}//每次执行1us
void Delay_ms(unsigned int xms){
    volatile unsigned int i, j;
    for (i = xms; i > 0; i--)
       for (j = 114; j > 0; j--); // 每次循环约1ms
}