#include "stdint.h"
#include "stdbool.h"

#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "inc/hw_memmap.h"

int a = 0;   // DÜZELTME: başlangıç değeri burada veriliyor

void main(void)
{

    SysCtlClockSet(SYSCTL_SYSDIV_5  |SYSCTL_USE_PLL  |SYSCTL_XTAL_16MHZ |SYSCTL_OSC_MAIN );
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);

    // DÜZELTME: PF0 kilitli, önce kilidi açılmalı
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = GPIO_LOCK_KEY;
    HWREG(GPIO_PORTF_BASE + GPIO_O_CR) |= GPIO_PIN_0;

    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE,GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3);
    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, GPIO_PIN_4|GPIO_PIN_0);

    // DÜZELTME: butonlar için pull-up direnci
    GPIOPadConfigSet(GPIO_PORTF_BASE, GPIO_PIN_4|GPIO_PIN_0, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);

 while(1){


   if(GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) == 0){   // DÜZELTME: basılınca 0 okunur

       if (a==0){

                 GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, GPIO_PIN_1);
                 SysCtlDelay(10000000);
                 GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, 0);
                 SysCtlDelay(10000000);
                 GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_2, GPIO_PIN_2);
                 SysCtlDelay(10000000);
                 GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_2, 0);
                 SysCtlDelay(10000000);
                 GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_3, GPIO_PIN_3);
                 SysCtlDelay(10000000);
                 GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_3, 0);
                 SysCtlDelay(10000000);

                 a++;

       }
       else if (a==1){

                 GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, GPIO_PIN_1);
                 SysCtlDelay(5000000);
                 GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, 0);
                 SysCtlDelay(5000000);
                 GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_2, GPIO_PIN_2);
                 SysCtlDelay(5000000);
                 GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_2, 0);
                 SysCtlDelay(5000000);
                 GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_3, GPIO_PIN_3);
                 SysCtlDelay(5000000);
                 GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_3, 0);
                 SysCtlDelay(5000000);

                 a++;

       }
       else if (a==2){

                 GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, GPIO_PIN_1);
                 SysCtlDelay(2000000);
                 GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, 0);
                 SysCtlDelay(2000000);
                 GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_2, GPIO_PIN_2);
                 SysCtlDelay(2000000);
                 GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_2, 0);
                 SysCtlDelay(2000000);
                 GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_3, GPIO_PIN_3);
                 SysCtlDelay(2000000);
                 GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_3, 0);
                 SysCtlDelay(2000000);

                 a=0;
       }

       while(GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) == 0);   // DÜZELTME: buton bırakılana kadar bekle

   }
   else if(GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_0) == 0){   // DÜZELTME: basılınca 0 okunur

      if(a==0){
          GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, GPIO_PIN_1);   // DÜZELTME: yakmak için GPIO_PIN_1
          a++;
      }
      else if (a==1){
          GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_2, GPIO_PIN_2);
          a++;
      }
      else if(a==2){
          GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_3, GPIO_PIN_3);
          a=0;
      }

      SysCtlDelay(500000);                                       // DÜZELTME: buton sıçramasını (debounce) önlemek için
      while(GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_0) == 0);      // DÜZELTME: buton bırakılana kadar bekle

   }

 }

}
