//-----------------------------------------------------------------
// 名称: ADC0832模数转换程序
//-----------------------------------------------------------------
#include "ADC0832.h"
#include <intrins.h>
#include <reg51.h>

sbit  DI0	=  P1^5;	//数据线
sbit  CLK	=  P1^4;	//时钟钟线
sbit  CS	=  P1^6;	//片选线
//-----------------------------------------------------------------
// 获取指定通道的A/D转换结果
//-----------------------------------------------------------------
unsigned char Get_CHx_AD_Value(unsigned char CH)
{    unsigned char i,test,adval,dat ;
     adval = 0x00;
     test = 0x00;
     CLK= 0;       //初始化
     DI0= 1;
     _nop_();
     CS = 0;
     _nop_();
     CLK = 1;
     _nop_();
   if ( CH == 0x00 )      //通道选择
   {
       CLK = 0;
       DI0 = 1;      //通道0的第一位
       _nop_();
       CLK = 1;
       _nop_();
       CLK = 0;
       DI0 = 0;      //通道0的第二位
       _nop_();
       CLK = 1;
       _nop_();
    }
    else
    {
       CLK = 0;
       DI0 = 1;      //通道1的第一位
       _nop_();
       CLK = 1;
       _nop_();
       CLK = 0;
       DI0 = 1;      //通道1的第二位
       _nop_();
       CLK = 1;
       _nop_();
    }
      CLK = 0;
      DI0 = 1;
    for( i = 0;i < 8;i++ )      //读取前8位的值
    {
       _nop_();
       adval <<= 1;
       CLK = 1;
       _nop_();
       CLK = 0;
       if (DI0)
          adval |= 0x01;
      else
          adval |= 0x00;
    }
      for (i = 0; i < 8; i++)      //读取后8位的值
      {
           test >>= 1;
           if (DI0)
              test |= 0x80;
           else
              test |= 0x00;
          _nop_();
          CLK = 1;
          _nop_();
          CLK = 0;
      }
      if (adval == test)      //比较前8位与后8位的值，如果不相同舍去。若一直出现显示为零，请将该行去掉
           dat = test;
      _nop_();
       CS = 1;        //释放ADC0832
       DI0 = 1;
       CLK = 1;
      return dat;
}
