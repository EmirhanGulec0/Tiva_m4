
#include "stdint.h"
#include "stdbool.h"
#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "inc/hw_adc.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "inc/hw_memmap.h"
#include "inc/tm4c123gh6pm.h"
#include "LcdLib.h"
#include "driverlib/adc.h"
#include "driverlib/adc.c"

// Ödev  LCD Saatinin yanına ADC verisini yaz Dahili sıcaklık veya SENSÖRLE ADC DEĞERİ 0000 OLACAK DEĞER GELİRSE XXXX OLACAK
// SHARP DEVELOPA ADC DEĞERİNİ GÖNDER

// İSTEYEN GRAFİKTE ÇİZDİREBİLİR
// İSTEYEN BUTOAN BASILSIN SHARPTA BASILDIĞINDA VERİYİ ALSIN


  uint32_t veri[4];
  uint32_t ortalama,TempValueC;

void ortal(){

    ADCIntClear(ADC0_BASE, 1); //1 NOLU FLAG SİL

    ADCSequenceDataGet(ADC0_BASE, 1, veri);
    ortalama = (veri[0]+veri[1]+veri[2]+veri[3])/4;
    TempValueC = (1475 - ((2475 * ortalama) / 4096)) / 10;


}


int main(void)
{

     SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN); // 40 MHz
     SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);

     while (!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0));


     ADCSequenceConfigure(ADC0_BASE, 1, ADC_TRIGGER_ALWAYS, 0);
     ADCSequenceStepConfigure(ADC0_BASE, 1, 0, ADC_CTL_TS);
     ADCSequenceStepConfigure(ADC0_BASE, 1, 1, ADC_CTL_TS);
     ADCSequenceStepConfigure(ADC0_BASE, 1, 2, ADC_CTL_TS);
     ADCSequenceStepConfigure(ADC0_BASE, 1, 3, ADC_CTL_TS|ADC_CTL_IE|ADC_CTL_END);


     ADCIntRegister(ADC0_BASE, 1, ortal);
     ADCIntClear(ADC0_BASE, 1); //1 NOLU FLAG SİL
     ADCIntEnable(ADC0_BASE, 1);
     IntEnable(INT_ADC0SS1);
     IntMasterEnable();

     ADCSequenceEnable(ADC0_BASE, 1); // 1 Nolu Sequence Başlatılır



   //  ADCProcessorTrigger(ADC0_BASE, 1); // 1 Nolu sequence sırayla 4 stepten ölçüm yapıyor


     while (1) {





     }



}
