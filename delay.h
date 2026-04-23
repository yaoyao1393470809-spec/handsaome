#include "beep.h"
#include "reg51.h"

// 间隙时间
#define GAP_TIME 20

// 蜂鸣器位定义
sbit beepSbit = P3^2;

/**
  * @brief  蜂鸣器控制
  * @param  sw 开关
  * @retval void
  */
void Beep_Control(bit sw)
{
    beepSbit = sw;
}

/**
  * @brief  蜂鸣器间隙控制
  * @retval void
  */
void Beep_GapControl(void)
{
    static unsigned int gapTimer = 0; // 间隙计数
    
    if(gapTimer == 1) // 开始 
    {
        beepSbit = 0; 
    }
    else if(gapTimer == GAP_TIME) // 达到间隙翻转
    {
        beepSbit = 1; 
    }
    else if(gapTimer == 2 * GAP_TIME) // 翻转间隙结束
    {
        gapTimer = 0;
    }
    gapTimer++; // 值增加1
}

