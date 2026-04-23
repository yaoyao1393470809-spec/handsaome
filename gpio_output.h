#include "flash.h"
#include "eeprom.h"

/**
  * flash存储地址
  */
#define FLASH_SAVE_ADDR 0x2000

/**
  * Flash数据存储数量
  */
#define FLASH_DATA_STORAGE_COUNT 21

/**
  * Flash运行时存储缓冲
  */
unsigned char idata flashRuntimeBuffer[FLASH_DATA_STORAGE_COUNT] = {0,};

/**
  * @brief 存储数据(地址第一个位置为是否写入过数据检测)(私有)
  * @retval void
  */
void Private_Flash_SaveValue(void)
{
    unsigned char idata i; // 定义变量
    
    IapEraseSector(FLASH_SAVE_ADDR);  // 擦除扇区
    IapProgramByte(FLASH_SAVE_ADDR, 0x12);  // 保存状态值
    
    // 循环写入
    for(i= 0; i < FLASH_DATA_STORAGE_COUNT; i++)
    {
        // 第一个存储的是状态值所以这里加1
        IapProgramByte(FLASH_SAVE_ADDR + i + 1, flashRuntimeBuffer[i]);  // 保存数据高八位
    }
}

/**
  * @brief 读取数据(私有)
  * @retval unsigned char 0读取成功 1未写入过
  */
unsigned char Private_Flash_ReadValue(void)
{
    unsigned char idata i; // 定义变量
    unsigned char idata saveStateValue = IapReadByte(FLASH_SAVE_ADDR); // 取状态值
    if(saveStateValue == 0x12) // 有写入
    {
        // 循环读取
        for(i= 0; i < FLASH_DATA_STORAGE_COUNT; i++)
        {
            flashRuntimeBuffer[i] = IapReadByte(FLASH_SAVE_ADDR + i + 1);
        }
        return 0;
    }
    else // 未写入过
    {
        return 1;
    }
}

/**
  * @brief 初始化
  * @retval unsigned char 0读取成功 1未写入过
  */
unsigned char Flash_Init(void)
{
    return Private_Flash_ReadValue();
}

/**
  * @brief 存储数据(地址第一个位置为是否写入过数据检测)
  * @param  num 存储第几个数据 0 - FLASH_DATA_STORAGE_COUNT
  * @param  value 值
  * @retval void
  */
void Flash_SaveUnsignedCharValue(unsigned char num, unsigned char value)
{
    // 更新值
    flashRuntimeBuffer[num] = value;
    // 存储
    Private_Flash_SaveValue();
}

/**
  * @brief 存储整型数据 注意下标一次会占两个
  * @param  num 存储第几个数据 0 - FLASH_DATA_STORAGE_COUNT
  * @param  value 值
  * @retval void
  */
void Flash_SaveUnsignedIntValue(unsigned char num, unsigned int value)
{
    // 更新值
    flashRuntimeBuffer[num] = value >> 8;
    flashRuntimeBuffer[num + 1] = value & 0xFF;
    // 存储
    Private_Flash_SaveValue();
}

/**
  * @brief 读取无符号字符型数据
  * @param  num 存储第几个数据 0 - FLASH_DATA_STORAGE_COUNT
  * @retval unsigned char 值
  */
unsigned char Flash_ReadUnsignedCharValue(unsigned char num)
{
    return flashRuntimeBuffer[num];
}

/**
  * @brief 读取无符号整型数据
  * @param  num 存储第几个数据 0 - FLASH_DATA_STORAGE_COUNT
  * @retval unsigned int 值
  */
unsigned int Flash_ReadUnsignedIntValue(unsigned char num)
{
    return flashRuntimeBuffer[num] * 256 + flashRuntimeBuffer[num + 1];
}
