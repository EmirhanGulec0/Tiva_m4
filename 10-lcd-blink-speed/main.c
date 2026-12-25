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


#define KIRMIZI_LED GPIO_PIN_1
#define SW1 GPIO_PIN_4
#define SW2 GPIO_PIN_0
#define ADIM_MS 100
#define MIN_MS 100
#define MAX_MS 2000

volatile uint32_t sure_ms = 500;




void LCD_Sure_Yaz(uint32_t sayi)
{
    char yazi[5];                                // 4 karakter + '\0'

    yazi[0] = '0' + (sayi / 1000);               // Binler  0+ var çünkü sayılar 31 32 diye gidiyor ve ('0'= 3) karşılık geliyor
    yazi[1] = '0' + ((sayi / 100) % 10);         // Yüzler
    yazi[2] = '0' + ((sayi / 10) % 10);          // Onlar
    yazi[3] = '0' + (sayi % 10);                 // Birler
    yazi[4] = '\0';                              // Metnin sonu

    if (sayi < 1000)
        yazi[0] = ' ';                           // 0500 yerine " 500"

    LCD_Yazi(yazi);
}





void Butonlari_Kontrol_Et(void) // SW1: sure_ms += ADIM_MS, SW2: sure_ms -= ADIM_MS
{
   static  bool sw1_basili = false;   // Değeri çağrılar arasında korunur
   static  bool sw2_basili = false;

    bool sw1_simdi = (GPIOPinRead(GPIO_PORTF_BASE, SW1) == 0);
    bool sw2_simdi = (GPIOPinRead(GPIO_PORTF_BASE, SW2) == 0);

    // SW1
    if (sw1_simdi && !sw1_basili)              // Yeni basıldı
    {
        bekle_ms(20);                          // Basma arkını bekle
        if (GPIOPinRead(GPIO_PORTF_BASE, SW1) == 0)
            sw1_basili = true;
    }
    else if (!sw1_simdi && sw1_basili)         // Yeni bırakıldı
    {
        bekle_ms(20);                          // Bırakma arkını bekle
        if (GPIOPinRead(GPIO_PORTF_BASE, SW1) != 0)
        {
            sw1_basili = false;
            if (sure_ms + ADIM_MS <= MAX_MS)
                sure_ms += ADIM_MS;
        }
    }

    // SW2
    if (sw2_simdi && !sw2_basili)
    {
        bekle_ms(20);
        if (GPIOPinRead(GPIO_PORTF_BASE, SW2) == 0)
            sw2_basili = true;
    }
    else if (!sw2_simdi && sw2_basili)
    {
        bekle_ms(20);
        if (GPIOPinRead(GPIO_PORTF_BASE, SW2) != 0)
        {
            sw2_basili = false;
            if (sure_ms >= MIN_MS + ADIM_MS)
                sure_ms -= ADIM_MS;
        }
    }
}




void Bekle_ve_Dinle(uint32_t ms) // beklerken her 10 ms'de butonlari kontrol eder
{
    static uint32_t onceki_sure = 0;   // Başlangıçtaki sure_ms ile aynı
    uint32_t gecen;

    for (gecen = 0; gecen < ms; gecen += 10)
    {
        bekle_ms(10);
        Butonlari_Kontrol_Et();

        if (sure_ms != onceki_sure)      // Süre değiştiyse eğer
        {
            LCD_Git(1, 7);               // Sayının başına git
            LCD_Sure_Yaz(sure_ms);       // Yeni değeri yaz
            onceki_sure = sure_ms;       // Yeni değeri hatırla
        }
    }
}
void Gpio_Baslat(){

    SYSCTL_RCGCGPIO_R |= 0x20;
    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R = 0x01;
    GPIO_PORTF_DIR_R  |= 0X02;
    GPIO_PORTF_AFSEL_R = 0x00;
    GPIO_PORTF_DEN_R = 0x13;
    GPIO_PORTF_PUR_R |= 0x11;


}





int main(void)
{

     SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ |
     SYSCTL_OSC_MAIN); // 40 MHz
     SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
     while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {}
     SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
     while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) {}
     Gpio_Baslat();
     GPIOPinTypeGPIOOutput(LCD_PORT, LCD_PIN_RS | LCD_PIN_E | LCD_PIN_DB4 | LCD_PIN_DB5 |LCD_PIN_DB6 |LCD_PIN_DB7);

     LCD_Baslat();
     LCD_Git(1, 1); LCD_Yazi("Time:");
     LCD_Git(1, 11); LCD_Yazi(" ms");
     bekle_ms(20);
     LCD_Komut(0x0C);   // Ekran açık, imleç kapalı, yanıp sönme kapalı 0000 1100

     while (1) {

         GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, KIRMIZI_LED);
         Bekle_ve_Dinle(sure_ms);
         GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, 0);
         Bekle_ve_Dinle(sure_ms);



     }



}
