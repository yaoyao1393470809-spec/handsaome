#include "gpio_output.h"
#include "reg51.h"
#include "delay.h"

// 间隙时间
#define GAP_TIME 4

/* 引脚 定义 */
sbit GpioOutput1 = P3^3; // 水泵

/**
  * @brief  GpioOutput 控制 按二进制控制 如 0x0001 就是第一个GPIO 控制 0x0003 就是第一个和第二个灯一起控制
  * @param  gpioOutputBit 位控制 最多16位
  * @param  gpioOutputState 状态
  * @retval void
  */
void GpioOutput_Control(unsigned short gpioOutputBit, unsigned char gpioOutputState)
{
    // 控制GpioOutput1
    if(gpioOutputBit & 0x0001) 
    {
        if(gpioOutputState)
        {
            GpioOutput1 = 1;
        }
        else
        {
            GpioOutput1 = 0;
        }  
    }
}

/**
  * @brief  GpioOutput 切换指定的引脚
  * @param  num 第几位Gpio态
  * @retval void
  */
void GpioOutput_ToggleControl(unsigned short num)
{
    switch(num)
    {
        case 0:
            GpioOutput1 = !GpioOutput1;
        break;
    }
}

/**
  * @brief  GpioOutput 控制 数字控制 
  * @param  num 第几位Gpio
  * @param  gpioOutputState 状态
  * @retval void
  */
void GpioOutput_NumberControl(unsigned short num, unsigned char gpioOutputState)
{
    GpioOutput_Control(0x0001 << num, gpioOutputState);
}

