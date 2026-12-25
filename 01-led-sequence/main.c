
#include "stdint.h"
#include "stdbool.h"

#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "inc/hw_memmap.h"

#include "inc/tm4c123gh6pm.h"





void main(void)
{

  SysCtlClockSet(SYSCTL_SYSDIV_5|SYSCTL_USE_PLL|SYSCTL_XTAL_16MHZ|SYSCTL_DSLP_OSC_MAIN);
  SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);

  GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE,GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3);

//

  while(1){

      GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, GPIO_PIN_1);
      SysCtlDelay(10000000);
      GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, GPIO_PIN_0);
      SysCtlDelay(10000000);
      GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_2, GPIO_HIGH_LEVEL);
      SysCtlDelay(10000000);
      GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_2, GPIO_LOW_LEVEL);
      SysCtlDelay(10000000);
      GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_3, GPIO_PIN_3);
      SysCtlDelay(10000000);
      GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_3, GPIO_LOW_LEVEL);
      SysCtlDelay(10000000);
  }


}
