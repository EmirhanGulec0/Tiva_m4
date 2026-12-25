/*
 * LcdLib.h
 *
 *  Created on: Oct 17, 2026
 *      Author: Emirhan
 */

#include "stdint.h"
#include "stdbool.h"
#include "inc/hw_memmap.h"
#include "driverlib/gpio.h"



#ifndef LCDLIB_H_
#define LCDLIB_H_

#define LCD_PORT       GPIO_PORTB_BASE
#define LCD_PIN_RS     GPIO_PIN_0
#define LCD_PIN_RW     GPIO_PIN_1
#define LCD_PIN_E      GPIO_PIN_2

#define LCD_PIN_DB4    GPIO_PIN_4


#define LCD_PIN_DB5    GPIO_PIN_5
#define LCD_PIN_DB6    GPIO_PIN_6
#define LCD_PIN_DB7    GPIO_PIN_7



void LcdFunctionSet(unsigned char DL_Bit,unsigned char N_Bit,unsigned char F_Bit);//+
/*
DL = 0 | 4bit
DL = 1 | 8bit

N=1
F=0

 */



void LcdProperty(unsigned char);//+
/*
  RS = 0
  D7-D4 Write Data
 */



void LcdInit();//+
/*
 1.System peripheral activate
 2.Sends 30h for three times
 3.Sets



 */




void LcdWrite(unsigned int Lcd_Row,unsigned int Lcd_Column,unsigned char Lcd_Disp_Value);
/*
 * First DDRAM Select
 * Delay
 * Second Write Value
 * RS = 1
 * D7-D4 Write Data
 */




/********************************************Extra Settings**************************************************/


void LcdDisplayControl(unsigned char D_Value,unsigned char C_Value,unsigned char B_Value);
/*
 * D = 1 Display opened
 * D = 0 Display opened
 * C = 1 Cursor visible
 * C = 0 Cursor unvisible
 * B = 1 Cursor blink on
 * B = 0 Cursor blink off
 */




void LcdEntryModeSet (unsigned char ID_Value, unsigned char SH_Value);
/*
 * DB_3 = 1
 * ID_Value = 1 cursor to the right (General usage)
 * ID_Value = 0 cursor to the left
 * SH_Value = 1 cursor shifted by ID_Value
 * SH_Value = 0 cursor static (General usage)
 */






void LcdClr(void);
/* RS = 0
   D7-D4 Write Data 01h

 */



void LcdReturnHome();
   /*
     DB1 = 1

     */






#endif /* LCDLIB_H_ */
