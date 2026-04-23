#include "delay.h"


// 系统时钟 单位M 
#define FOSC 1


// 软件延时微秒
void Delay_Us(unsigned int us)
{
    us *= FOSC;
    while(us--); // 循环递减
}

// 软件延时毫秒
void Delay_Ms(unsigned int ms)
{
    unsigned int j; // 声明变量
    for(; ms; ms--) // 循环延时
        for(j = 0; j < 110 * FOSC; j++);
}

