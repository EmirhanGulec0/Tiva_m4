//Includes
#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "inc/tm4c123gh6pm.h"

#define KIRMIZI_LED GPIO_PIN_1
#define SW1 GPIO_PIN_4
#define SW2 GPIO_PIN_0
#define ADIM_MS 100
#define MIN_MS 100
#define MAX_MS 2000

volatile uint32_t sure_ms = 500;

void bekle_ms(uint32_t ms) { SysCtlDelay((SysCtlClockGet() / 3000) * ms); }

/*
void Butonlari_Kontrol_Et(void)
{

    if(GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) == 0){
        bekle_ms(20);
         if(GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) == 0){

             while (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) == 0) {}
             bekle_ms(20);

             if(sure_ms == 2000){
                 return;

             }
              else{
                  sure_ms += 100;

              }

         }
         else{
             return;
         }
    }

    else if (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_0) == 0){
        bekle_ms(20);
         if (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_0) == 0){

             while (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_0) == 0) {}
             bekle_ms(20);

             if(sure_ms == 100){
                 return;

             }
              else{
                  sure_ms -= 100;

              }
         }
         else{
             return;
         }
    }

    else{

        return;
    }


}
*/

void Butonlari_Kontrol_Et(void) // SW1: sure_ms += ADIM_MS, SW2: sure_ms -= ADIM_MS
{
   static  bool sw1_basili = false;   // Değeri çağrılar arasında korunur static ondan var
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

    uint32_t gecen;

    for (gecen = 0; gecen < ms; gecen += 10)
    {
        bekle_ms(10);              // 10 ms bekle
        Butonlari_Kontrol_Et();    // Butonlara bak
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
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) {}

    Gpio_Baslat();

    while(1){

         GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, KIRMIZI_LED);
         Bekle_ve_Dinle(sure_ms);
         GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, 0);
         Bekle_ve_Dinle(sure_ms);




    }




}
