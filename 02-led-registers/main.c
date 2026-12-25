#include <stdint.h>              // uint32_t için (her zaman en üstte)
#include "inc/tm4c123gh6pm.h"    // register tanımları

int main(void) {
    volatile uint32_t i;

    SYSCTL_RCGCGPIO_R |= 0x20;              // Port F saatini aç
    while ((SYSCTL_PRGPIO_R & 0x20) == 0);  // Hazır olmasını bekle
    GPIO_PORTF_DIR_R |= 0x0E;               // PF1-PF3 çıkış
    GPIO_PORTF_DEN_R |= 0x0E;               // Dijital fonksiyonu aç

    while (1) {
        GPIO_PORTF_DATA_R = 0x02;           // Kırmızı
        for (i = 0; i < 1000000; i++);
        GPIO_PORTF_DATA_R = 0x04;           // Mavi
        for (i = 0; i < 1000000; i++);
        GPIO_PORTF_DATA_R = 0x08;           // Yeşil
        for (i = 0; i < 1000000; i++);
    }
}
