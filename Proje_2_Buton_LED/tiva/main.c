#include <stdint.h>
#include <stdbool.h>

#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_gpio.h"

#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"

/* Kart uzerindeki LED ve butonlar */
#define KIRMIZI_LED    GPIO_PIN_1
#define SW1            GPIO_PIN_4
#define SW2            GPIO_PIN_0
#define BUTONLAR       (SW1 | SW2)

/* Sure ayarlari */
#define BASLANGIC_MS   500U
#define ADIM_MS        100U
#define MIN_MS         100U
#define MAX_MS         2000U

/* Kontrol ve buton dogrulama araliklari */
#define KONTROL_MS     10U
#define DEBOUNCE_MS    20U

uint32_t sure_ms = BASLANGIC_MS;


/* Yaklasik milisaniye beklemesi */
void bekle_ms(uint32_t ms)
{
    SysCtlDelay((SysCtlClockGet() / 3000U) * ms);
}


/*
 * Bu fonksiyon her 10 ms'de bir cagrilir.
 * Buton durumunu dogrular ve sadece yeni basisi isler.
 */
void Butonlari_Kontrol_Et(void)
{
    /*
     * static degiskenler, fonksiyon bittiginde
     * degerlerini kaybetmez.
     */
    static uint32_t aday_durum = 0U;
    static uint32_t kararli_durum = 0U;
    static uint32_t dogrulama_ms = 0U;

    uint32_t okunan;
    uint32_t yeni_basilan;

    /*
     * Donanimda basili buton 0 okunur.
     * Tersini alip maskeleyerek:
     * basili butonu 1, birakilani 0 olarak temsil ediyoruz.
     */
    okunan = (~GPIOPinRead(GPIO_PORTF_BASE, BUTONLAR))
             & BUTONLAR;

    if (okunan != aday_durum)
    {
        /* Yeni bir durum goruldu: dogrulamayi bastan baslat. */
        aday_durum = okunan;
        dogrulama_ms = 0U;
    }
    else
    {
        /* Ayni durum suruyorsa dogrulama suresini ilerlet. */
        if (dogrulama_ms < DEBOUNCE_MS)
        {
            dogrulama_ms += KONTROL_MS;
        }

        if ((dogrulama_ms >= DEBOUNCE_MS) &&
            (aday_durum != kararli_durum))
        {
            /*
             * Once birakilmis olup simdi basilan butonlari bul.
             * Basili tutulan buton yeniden islem uretmez.
             */
            yeni_basilan = aday_durum & (~kararli_durum);

            /* Dogrulanmis yeni durumu kaydet. */
            kararli_durum = aday_durum;

            /* Yalnizca SW1 basiliysa sureyi artir. */
            if ((kararli_durum == SW1) &&
                ((yeni_basilan & SW1) != 0U))
            {
                if (sure_ms < MAX_MS)
                {
                    sure_ms += ADIM_MS;
                }
            }

            /* Yalnizca SW2 basiliysa sureyi azalt. */
            else if ((kararli_durum == SW2) &&
                     ((yeni_basilan & SW2) != 0U))
            {
                if (sure_ms > MIN_MS)
                {
                    sure_ms -= ADIM_MS;
                }
            }

            /* Iki buton birlikte basiliysa islem yapilmaz. */
        }
    }
}


int main(void)
{
    uint32_t gecen_ms = 0U;
    bool led_yanik = true;

    /* Sistem saatini 40 MHz yap. */
    SysCtlClockSet(
        SYSCTL_SYSDIV_5 |
        SYSCTL_USE_PLL |
        SYSCTL_XTAL_16MHZ |
        SYSCTL_OSC_MAIN
    );

    /* Port F'yi etkinlestir. */
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);

    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF))
    {
    }

    /* SW2'nin bagli oldugu PF0 pininin kilidi acıldı. */
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = GPIO_LOCK_KEY;
    HWREG(GPIO_PORTF_BASE + GPIO_O_CR) |= SW2;
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = 0U;

    /* Kirmizi LED pini cikis yapıldı. */
    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, KIRMIZI_LED);

    /* Buton pinleri giris yapıldı. */
    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, BUTONLAR );

    /* Butonlarin dahili pull-up direncleri etkinlestirildi. */
    GPIOPadConfigSet( GPIO_PORTF_BASE, BUTONLAR,GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);

    /* Baslangicta LED'i yak. */
    GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, KIRMIZI_LED );

    while (1)
    {
        /* Tek seferde uzun beklemek yerine kisa bekle. */
        bekle_ms(KONTROL_MS);

        /* Gerceklesen beklemeyi sayaca ekle. */
        gecen_ms += KONTROL_MS;

        /* LED yanarken de sonukken de butonlari kontrol et. */
        Butonlari_Kontrol_Et();

        /* Guncel hedef sure dolduysa LED durumunu degistir. */
        if (gecen_ms >= sure_ms)
        {
            gecen_ms = 0U;
            led_yanik = !led_yanik;

            if (led_yanik)
            {
                GPIOPinWrite(
                    GPIO_PORTF_BASE,
                    KIRMIZI_LED,
                    KIRMIZI_LED
                );
            }
            else
            {
                GPIOPinWrite(
                    GPIO_PORTF_BASE,
                    KIRMIZI_LED,
                    0U
                );
            }
        }
    }
}
