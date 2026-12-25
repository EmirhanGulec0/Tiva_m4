/*
 * Lcdlib.h
 *
 *  Created on: Nov 3, 2026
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
#define LCD_PIN_E      GPIO_PIN_1
#define LCD_PIN_RW     0x00

#define LCD_PIN_DB4    GPIO_PIN_4
#define LCD_PIN_DB5    GPIO_PIN_5
#define LCD_PIN_DB6    GPIO_PIN_6
#define LCD_PIN_DB7    GPIO_PIN_7


void LCD_Baslat(void); //LCD başlatımını yapar


void LCD_Komut(uint8_t komut); //Ayar yapmamızı sağlar


void LCD_Karakter(char karakter); // 1 karakter gönderir

void LCD_Temizle(void);


void LCD_Git(uint8_t satir, uint8_t sutun); // Satır ve sutuna gider


void LCD_Yazi(const char *s); //"Emirhan" Gibisinden veri gönderilir

void bekle_ms(uint32_t ms);




#endif /* LCDLIB_H_ */
