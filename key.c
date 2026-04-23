#ifndef __FLASH_H__
#define __FLASH_H__

unsigned char Flash_Init(void);
void Flash_SaveUnsignedCharValue(unsigned char num, unsigned char value);
void Flash_SaveUnsignedIntValue(unsigned char num, unsigned int value);
unsigned char Flash_ReadUnsignedCharValue(unsigned char num);
unsigned int Flash_ReadUnsignedIntValue(unsigned char num);

#endif
