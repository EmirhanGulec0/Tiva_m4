// Includes
#include <stdint.h>
#include <stdbool.h>

#include "inc/hw_types.h"
#include "inc/hw_memmap.h"
#include "inc/hw_ints.h"            // INT_TIMER0A
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/timer.h"        // Timer fonksiyonları
#include "driverlib/interrupt.h"    // Kesme fonksiyonları

#include "LcdLib.h"

#define KIRMIZI_LED GPIO_PIN_1

// Kesme ile ana program arasında paylaşılan değişkenler (volatile şart)
volatile uint8_t saniye = 0;
volatile uint8_t dakika = 0;
volatile uint8_t saat   = 0;
volatile bool    guncelle = true;   // true ise LCD yeniden yazılır


// TIMER0A KESME FONKSİYONU — her 1 saniyede bir çalışır
void Timer0A_Kesme(void)
{
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);

    saniye++;

    if (saniye >= 60)
    {
        saniye = 0;
        dakika++;
    }

    if (dakika >= 60)
    {
        dakika = 0;
        saat++;
    }

    if (saat >= 24)
        saat = 0;

    guncelle = true;                // Ana döngüye "LCD'yi yaz" haberi ver
}


int main(void)
{
    char yazi[9];                   // "SS:DD:SN" = 8 karakter + '\0'

    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ |
                   SYSCTL_OSC_MAIN);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);


    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, KIRMIZI_LED);
    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_PIN_RS | LCD_PIN_E | LCD_PIN_DB4 |
                          LCD_PIN_DB5 | LCD_PIN_DB6 | LCD_PIN_DB7);

    LCD_Baslat();
    LCD_Git(1, 1); LCD_Yazi("Zaman:");
    bekle_ms(20);
    LCD_Komut(0x0C);                // Ekran açık, imleç kapalı, yanıp sönme kapalı

    // ---------------- TIMER0 AYARLARI ----------------
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0)) {}

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1);

    TimerIntRegister(TIMER0_BASE, TIMER_A, Timer0A_Kesme);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    IntEnable(INT_TIMER0A);
    IntMasterEnable();

    TimerEnable(TIMER0_BASE, TIMER_A);
    // --------------------------------------------------

    while (1)
    {
        if (guncelle)
        {
            guncelle = false;

            // Sayıları karaktere çevir ('0' eklenince rakam ASCII karakter olur)
            yazi[0] = '0' + (saat / 10);     // Saat onlar
            yazi[1] = '0' + (saat % 10);     // Saat birler
            yazi[2] = ':';
            yazi[3] = '0' + (dakika / 10);   // Dakika onlar
            yazi[4] = '0' + (dakika % 10);   // Dakika birler
            yazi[5] = ':';
            yazi[6] = '0' + (saniye / 10);   // Saniye onlar
            yazi[7] = '0' + (saniye % 10);   // Saniye birler
            yazi[8] = '\0';                  // Metnin sonu

            LCD_Git(1, 8);          // "Zaman: " yazısından sonrası
            LCD_Yazi(yazi);         // SS:DD:SN yaz

            // LED saniyede bir yanıp sönsün: çift saniyede yanar, tek saniyede söner

            if (saniye % 2 == 0)
                GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, KIRMIZI_LED);
            else
                GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, 0);
        }
    }
}
