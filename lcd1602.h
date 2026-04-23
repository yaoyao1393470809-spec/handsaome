#include "key.h"
#include "reg51.h"
#include "delay.h"

// 按钮位定义
sbit KEY1 = P1^0;
sbit KEY2 = P1^1;
sbit KEY3 = P1^2;
sbit KEY4 = P1^3;

/**
  * @brief  按键扫描
  * @param  mode:0 / 1  
  * @retval unsigned char 返回按下的按钮 0为未按下
  */
unsigned char Key_Scan(bit mode)
{
    static unsigned char keyUpFlag = 1; // 按钮松开标志
    
    if (mode) // 支持连按
    {
        keyUpFlag = 1;
    } 
    
	if(keyUpFlag == 1 && (KEY1 == 0 || KEY2 == 0 || KEY3 == 0 || KEY4 == 0))//任意按键按下
	{
		Delay_Ms(10);// 消抖
        
		keyUpFlag = 0; // 按钮按下
        
        // 判断按下按钮
		if(KEY1 == 0)
        {
			return 1;
        }
		else if(KEY2 == 0)
        {
			return 2;
        }
		else if(KEY3 == 0)
        {
			return 3;
        }
		else if(KEY4 == 0)
        {
			return 4;	
        }
	}
	else if(KEY1 == 1 && KEY2 == 1 && KEY3 == 1 && KEY4 == 1)	//无按键按下
	{
		keyUpFlag = 1; // 按钮松开		
	}
	return 0;
}

