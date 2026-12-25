// Includes
#include <stdint.h>
#include <stdbool.h>

#include "inc/hw_types.h"
#include "inc/hw_memmap.h"
#include "inc/hw_ints.h"            // INT_TIMER0A
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "inc/hw_adc.h"
#include "driverlib/pin_map.h"      // GPIO_PA0_U0RX, GPIO_PA1_U0TX
#include "driverlib/timer.h"
#include "driverlib/interrupt.h"
#include "driverlib/uart.h"
#include "driverlib/adc.h"
#include "driverlib/adc.c"
#include "LcdLib.h"

/*  Saat üst satırda çalışır.
 *  SharpDevelop'tan gelen paketler:
 *     "S14:25:00\n"  -> saati ayarla
 *     "VMerhaba\n"   -> alt satıra yaz (max 16 karakter)
 *  Kart her pakete "OK" ya da "ERR" ile cevap verir.
 */

#define KIRMIZI_LED GPIO_PIN_1
#define BUF_MAX     24

// Kesme ile ana program arasında paylaşılan değişkenler (volatile şart)
volatile uint8_t saniye = 0;
volatile uint8_t dakika = 0;
volatile uint8_t saat   = 0;
volatile bool    guncelle = true;   // true ise LCD'deki saat yeniden yazılır
volatile uint32_t ortalama,TempValueC;
uint32_t veri[4];
char    rxBuf[BUF_MAX];             // UART'tan gelen paket burada birikir
uint8_t rxIdx = 0;


//ADC0 KESME FONKSİYONU
 void ortal(void){

    char derece[4];

    ADCIntClear(ADC0_BASE, 1); //1 NOLU FLAG SİL

    ADCSequenceDataGet(ADC0_BASE, 1, veri);
    ortalama = (veri[0]+veri[1]+veri[2]+veri[3])/4;
    TempValueC = (1475 - ((2475 * ortalama) / 4096)) / 10;

    derece[0] = '0' + (TempValueC / 10);
    derece[1] = '0' + (TempValueC % 10);
    derece[2] = 'C';
    derece[3] = '\0';

    LCD_Git(2, 14);
    LCD_Yazi(derece);




}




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

    guncelle = true;
}


// ---------------- YARDIMCI FONKSİYONLAR ----------------

static void UART_Yazi(const char *s)
{
    while (*s)
        UARTCharPut(UART0_BASE, *s++);
}

static bool RakamMi(char c)
{
    return (c >= '0' && c <= '9');
}


// Alt satir Temizler
static void AltSatiraYaz(const char *metin)
{
    char satir[17];
    uint8_t i = 0;

    while (i < 16 && metin[i] != '\0') { satir[i] = metin[i]; i++; }
    while (i < 16) satir[i++] = ' ';
    satir[16] = '\0';

    LCD_Git(2, 1);
    LCD_Yazi(satir);
}

// Üst satırdaki saati yazar
static void SaatiYaz(void)
{
    char yazi[9];                   // "SS:DD:SN" = 8 karakter + '\0'
    uint8_t s, d, sn;

    IntMasterDisable();             // Okurken kesme araya girmesin
    s = saat; d = dakika; sn = saniye;
    IntMasterEnable();

    yazi[0] = '0' + (s / 10);
    yazi[1] = '0' + (s % 10);
    yazi[2] = ':';
    yazi[3] = '0' + (d / 10);
    yazi[4] = '0' + (d % 10);
    yazi[5] = ':';
    yazi[6] = '0' + (sn / 10);
    yazi[7] = '0' + (sn % 10);
    yazi[8] = '\0';

    LCD_Git(1, 8);                  // "Zaman: " yazısından sonrası
    LCD_Yazi(yazi);

    // LED: çift saniyede yanar, tek saniyede söner
    if (sn % 2 == 0)
        GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, KIRMIZI_LED);
    else
        GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, 0);
}

// Gelen paketi çözümle (parse)
static void PaketIsle(char *buf, uint8_t len)
{
    if (len == 0) return;

    if (buf[0] == 'S')
    {
        // Beklenen: S HH:MM:SS  -> toplam 9 karakter
        if (len == 9 && buf[3] == ':' && buf[6] == ':' &&
            RakamMi(buf[1]) && RakamMi(buf[2]) &&
            RakamMi(buf[4]) && RakamMi(buf[5]) &&
            RakamMi(buf[7]) && RakamMi(buf[8]))
        {
            uint8_t s  = (buf[1] - '0') * 10 + (buf[2] - '0');
            uint8_t d  = (buf[4] - '0') * 10 + (buf[5] - '0');
            uint8_t sn = (buf[7] - '0') * 10 + (buf[8] - '0');

            if (s < 24 && d < 60 && sn < 60)
            {
                IntDisable(INT_TIMER0A);
                saat = s; dakika = d; saniye = sn;
                TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1); // saniye baştan başlasın
                IntEnable(INT_TIMER0A);

                guncelle = true;
                UART_Yazi("OK\r\n");
                return;
            }
        }
        UART_Yazi("ERR\r\n");
    }
    else if (buf[0] == 'V')
    {
        AltSatiraYaz(&buf[1]);      // 'V' harfini atla, metni yaz
        UART_Yazi("OK\r\n");
    }
    else
    {
        UART_Yazi("ERR\r\n");
    }
}


int main(void)
{
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ |
                   SYSCTL_OSC_MAIN);                // 40 MHz

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);    // UART pinleri
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);    // LCD
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);    // LED
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_UART0))  {}
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0)) {}
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0)) {}
    // ---------------- GPIO / LCD ----------------
    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, KIRMIZI_LED);
    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_PIN_RS | LCD_PIN_E | LCD_PIN_DB4 |
                          LCD_PIN_DB5 | LCD_PIN_DB6 | LCD_PIN_DB7);

    LCD_Baslat();
    LCD_Git(1, 1); LCD_Yazi("Zaman:");
    bekle_ms(20);
    LCD_Komut(0x0C);                // Ekran açık, imleç kapalı
    AltSatiraYaz("Veri bekleniyor");

    // ---------------- UART0 AYARLARI ----------------
    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);

    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 9600,
                        UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE);
    UARTEnable(UART0_BASE);

    // ---------------- TIMER0 AYARLARI ----------------
    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1);

    TimerIntRegister(TIMER0_BASE, TIMER_A, Timer0A_Kesme);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    IntEnable(INT_TIMER0A);


    TimerEnable(TIMER0_BASE, TIMER_A);
    // ------------------ADC0 AYARLARI------------------
    ADCSequenceConfigure(ADC0_BASE, 1, ADC_TRIGGER_PROCESSOR, 1);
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

    UART_Yazi("HAZIR\r\n");

    while (1)
    {
        // ---- 1) UART'tan gelen karakterleri topla ----
        while (UARTCharsAvail(UART0_BASE))
        {
            char c = (char)UARTCharGet(UART0_BASE);


            if (c == '\n')                  // Paket bitti -> çözümle
            {
                rxBuf[rxIdx] = '\0';
                PaketIsle(rxBuf, rxIdx);
                rxIdx = 0;
            }
            else if (rxIdx < BUF_MAX - 1)
            {
                rxBuf[rxIdx] = c;
                rxIdx = rxIdx + 1;
            }
            else                            // Taşma -> paketi at
            {
                rxIdx = 0;
                UART_Yazi("ERR\r\n");
            }
        }

        // ---- 2) Saniye değiştiyse saati yenile ----
        if (guncelle)
        {
            char tx[6];                     // "T25\r\n" + '\0'
                       uint32_t t = TempValueC;

                       guncelle = false;
                       SaatiYaz();

                       // ---- Sıcaklığı SharpDevelop'a gönder ----
                       if (t > 99) t = 99;
                       tx[0] = 'T';
                       tx[1] = '0' + (t / 10);
                       tx[2] = '0' + (t % 10);
                       tx[3] = '\r';
                       tx[4] = '\n';
                       tx[5] = '\0';
                       UART_Yazi(tx);

                       ADCProcessorTrigger(ADC0_BASE, 1);
        }



    }
}
