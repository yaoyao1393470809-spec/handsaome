#ifndef __GPIO_OUTPUT_H__
#define __GPIO_OUTPUT_H__

void GpioOutput_Control(unsigned short ledBit, unsigned char ledState);
void GpioOutput_ToggleControl(unsigned short num);
void GpioOutput_NumberControl(unsigned short num, unsigned char ledState);
void GpioOutput_NumberToggleControl(unsigned short num);

#endif
