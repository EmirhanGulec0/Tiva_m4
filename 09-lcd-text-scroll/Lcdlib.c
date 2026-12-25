/*
 * Lcdlib.c
 *
 *  Created on: Nov 3, 2026
 *      Author: Emirhan
 */

#include "stdint.h"
#include "stdbool.h"

#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "inc/hw_memmap.h"
#include "inc/tm4c123gh6pm.h"
#include "LcdLib.h"

void bekle_ms(uint32_t ms) {
    SysCtlDelay((SysCtlClockGet() / 3000) * ms);

}

static void Send30H(){

    GPIOPinWrite(LCD_PORT,LCD_PIN_RS|LCD_PIN_RW, 0);
    GPIOPinWrite(LCD_PORT,LCD_PIN_DB4|LCD_PIN_DB5|LCD_PIN_DB6|LCD_PIN_DB7, 0x30);
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 0x02);
    SysCtlDelay(1000);
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 0);

}
static void Send20H(){

    GPIOPinWrite(LCD_PORT,LCD_PIN_RS|LCD_PIN_RW, 0);
    GPIOPinWrite(LCD_PORT,LCD_PIN_DB4|LCD_PIN_DB5|LCD_PIN_DB6|LCD_PIN_DB7, 0x20);
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 0x02);
    SysCtlDelay(1000);
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 0);

}



static void LCD_Yarim(uint8_t veri){


    GPIOPinWrite(LCD_PORT,LCD_PIN_DB4|LCD_PIN_DB5|LCD_PIN_DB6|LCD_PIN_DB7, (veri & 0xf0));
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 0x02);
    SysCtlDelay(1000);
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 0);
    SysCtlDelay(1000);



    GPIOPinWrite(LCD_PORT,LCD_PIN_DB4|LCD_PIN_DB5|LCD_PIN_DB6|LCD_PIN_DB7, (veri & 0x0f) << 4 );
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 0x02);
    SysCtlDelay(1000);
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 0);
    SysCtlDelay(1000);


}

void LCD_Komut(uint8_t komut) // RS = 0, once ust sonra alt 4 bit
{
    GPIOPinWrite(LCD_PORT,LCD_PIN_RS|LCD_PIN_RW, 0);
    LCD_Yarim(komut);

}

void LCD_Karakter(char c) // RS = 1, once ust sonra alt 4 bit
{
    GPIOPinWrite(LCD_PORT,LCD_PIN_RW, 0);
    GPIOPinWrite(LCD_PORT,LCD_PIN_RS, 1);
    LCD_Yarim(c);




}

void LCD_Git(uint8_t satir, uint8_t sutun){

    unsigned char Lcd_Address;

        if(satir == 1){

            Lcd_Address = ((sutun - 0x01) & 0x0F) ;
            Lcd_Address = Lcd_Address | 0x80; // DB7 1 yapılır DDRAM razıcağım bildirilir

        }
        else if (satir == 2){

            Lcd_Address = ((sutun - 0x01) & 0x0F) + 0x40 ;
            Lcd_Address = Lcd_Address | 0x80; // DB7 1 yapılır DDRAM razıcağım bildirilir

        }
        else{
            return;
            //LCD_ERROR
        }


      LCD_Komut(Lcd_Address);
      SysCtlDelay(10000);

}
void LCD_Baslat(void)
{

    bekle_ms(50);

     Send30H();
     bekle_ms(5);
     Send30H();
     bekle_ms(1);
     Send30H();
     bekle_ms(1);

     Send20H();
     bekle_ms(1);
     LCD_Komut(0x28);
     bekle_ms(1);
     LCD_Komut(0x0F);
     bekle_ms(1);
     LCD_Temizle();
     bekle_ms(2);
     LCD_Komut(0x06);
     bekle_ms(2);


}

void LCD_Yazi(const char *s){

    while (*s)
    {
        LCD_Karakter(*s);
        s++; //s burda ilk harfin adresi

    }




}





void LCD_Temizle(){

 LCD_Komut(0x01); //delay koymadım sonrasına kullanımdan sonra delay koy

}
































