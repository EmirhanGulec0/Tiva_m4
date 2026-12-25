//Includes
#include "stdint.h"
#include "stdbool.h"

#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "inc/hw_memmap.h"

#include "inc/tm4c123gh6pm.h"
#include "LcdLib.h"





int main(void)
{

     SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ |
     SYSCTL_OSC_MAIN); // 40 MHz
     SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
     while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {}
     GPIOPinTypeGPIOOutput(LCD_PORT, LCD_PIN_RS | LCD_PIN_E | LCD_PIN_DB4 | LCD_PIN_DB5 |LCD_PIN_DB6 |LCD_PIN_DB7);

     LCD_Baslat();
     LCD_Git(1, 2); LCD_Yazi("Emirhan Gulec");
     LCD_Git(2, 2); LCD_Yazi("OGRENCI NO");
     bekle_ms(3000);
     LCD_Temizle();
     bekle_ms(300);
     LCD_Git(1, 5); LCD_Yazi("Kaydirma");
     LCD_Git(2, 7); LCD_Yazi("Acik");
     LCD_Komut(0x0C);   // Ekran açık, imleç kapalı, yanıp sönme kapalı 0000 1100
     bekle_ms(1000);

     while (1) {

         uint8_t i;

         for (i = 0; i < 4 + 8; i++)   // 16 sütun + 12 harf
         {
             LCD_Komut(0x18);            // Ekranı 1 sütun sola kaydır 0001 1000  // Sağ ise 0001 1100 -->1C
             bekle_ms(300);
         }






     }



}
