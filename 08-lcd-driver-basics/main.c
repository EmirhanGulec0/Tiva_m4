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




/**
 * main.c
 */

int main(void)
{

    SysCtlClockSet(SYSCTL_SYSDIV_1 | SYSCTL_USE_OSC | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

   LcdInit();

   while(1){

       LcdWrite(1, 1, 'A');
       LcdWrite(1, 2, 'L');



   }





}
