#include <stdint.h>
#include <stdbool.h>

#include "inc/hw_memmap.h"
#include "inc/hw_ints.h"
#include "driverlib/interrupt.h"
#include "driverlib/timer.h"
#include "driverlib/gpio.h"         // Pin configurasyonu
#include "driverlib/sysctl.h"       // Clock

#define LCD_PORT  GPIO_PORTB_BASE
#define LCD_RS    GPIO_PIN_0       // RS pini komut veya karakter secimi
#define LCD_E     GPIO_PIN_1       // PB1: LCD'ye veri alma darbesi
#define LCD_DATA  (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

/* Acilista gosterilecek saati buradan ayarla (24 saat bicimi). */
#define BASLANGIC_SAAT    9
#define BASLANGIC_DAKIKA  30
#define BASLANGIC_SANIYE   20

#if BASLANGIC_SAAT < 0 || BASLANGIC_SAAT > 23 || \
    BASLANGIC_DAKIKA < 0 || BASLANGIC_DAKIKA > 59 || \
    BASLANGIC_SANIYE < 0 || BASLANGIC_SANIYE > 59
#error "Gecersiz baslangic saati."
#endif

#define DAKIKADA_SANIYE 60U
#define SAATTE_SANIYE   3600U
#define GUNDE_SANIYE    86400U

#define LCD_GENISLIK   16U
#define SAAT_SATIRI    2U
#define SAAT_SUTUNU    ((LCD_GENISLIK - 8U) / 2U)
#define DAKIKA_SUTUNU  (SAAT_SUTUNU + 3U)
#define SANIYE_SUTUNU  (SAAT_SUTUNU + 6U)

/* Kesme yazar, ana dongu tek bir 32-bit okumayla zamani alir. */
static volatile uint32_t gun_saniyesi = BASLANGIC_SAAT * SAATTE_SANIYE
                                      + BASLANGIC_DAKIKA * DAKIKADA_SANIYE
                                      + BASLANGIC_SANIYE;

static void bekle_us(uint32_t us)
{


    SysCtlDelay((SysCtlClockGet() / 3000000U) * us);
}

static void bekle_ms(uint32_t ms)
{

    SysCtlDelay((SysCtlClockGet() / 3000U) * ms);
}

void LCD_Yarim(uint8_t veri)
{

    GPIOPinWrite(LCD_PORT, LCD_DATA, veri & 0xF0U);
    bekle_us(1);                             // Veri pinlerinin oturmasini bekle.

    GPIOPinWrite(LCD_PORT, LCD_E, LCD_E);     // E pini 1 oldu
    bekle_us(1);
    GPIOPinWrite(LCD_PORT, LCD_E, 0);         // E 0'a inince LCD veriyi alir
    bekle_us(1);
}

void LCD_Komut(uint8_t komut)
{
    GPIOPinWrite(LCD_PORT, LCD_RS, 0);       // RS = 0: gelen bayt komut

    LCD_Yarim(komut);                       // Once ust dort biti gonder
    LCD_Yarim((uint8_t)(komut << 4));       // Alt dort biti uste alip gonder

    // RW topraga bagli. LCD'nin islemi bitirip bitirmedigini okumak yerine komuttan sonra bekliyoruz

    if (komut == 0x01U || komut == 0x02U)
    {
        bekle_ms(2);                        // Temizleme ve basa donme diger komutlara göre daha uzun surer
    }
    else
    {
        bekle_us(50);
    }
}

void LCD_Karakter(char c)
{
    uint8_t veri = (uint8_t)c;

    GPIOPinWrite(LCD_PORT, LCD_RS, LCD_RS); // RS = 1: gelen bayt karakter olacak

    LCD_Yarim(veri);                        // Karakterin ust dort bitini gonder
    LCD_Yarim((uint8_t)(veri << 4));        // Karakterin alt dort bitini gonder

    bekle_us(50);                          // LCD karakteri yazana kadar bekle
}

void LCD_Temizle(void)
{
    LCD_Komut(0x01);                       // Ekrani sil ve imleci basa al
}

void LCD_Git(uint8_t satir, uint8_t sutun)
{
    // Satir numarasi 1 veya 2. Sutun numarasi 0'dan basliyor 0-15 sutun
    if (satir == 1)
    {
        LCD_Komut((uint8_t)(0x80U + sutun)); // Ilk satirin basina sutunu ekle
    }
    else if (satir == 2)
    {
        LCD_Komut((uint8_t)(0xC0U + sutun)); // Ikinci satirin basina sutunu ekle
    }
}

void LCD_Baslat(void)
{
    GPIOPinWrite(LCD_PORT, LCD_RS | LCD_E | LCD_DATA, 0);
                                          // Kontrol ve veri pinleri 0'dan baslayacak
    bekle_ms(50);                          //  LCD'nin hazir olmasini bekler

    // Bu ilk adimlarda her cagri dort bit ve bir E darbesi gonderir
    LCD_Yarim(0x30);                      // Ilk baslatma gonderimi
    bekle_ms(5);
    LCD_Yarim(0x30);                      // Ikinci baslatma gonderimi
    bekle_ms(5);
    LCD_Yarim(0x30);                      // Ucuncu baslatma gonderimi
    bekle_ms(5);

    LCD_Yarim(0x20);                      // LCD'yi 4-bit moda gecirir
    bekle_ms(1);

    // LCD artik bir bayti iki parca olarak alacak.
    LCD_Komut(0x28);                      // 4-bit, iki satir, 5x8 karakter
    LCD_Komut(0x0C);                      // Ekran acik, imlec kapali
    LCD_Komut(0x06);                      // Her harften sonra imlec saga ilerler
    LCD_Temizle();                        // Yazmaya bos ekranla baslar
}

static void LCD_IkiRakam(uint32_t sayi)
{
    LCD_Karakter((char)('0' + sayi / 10U));
    LCD_Karakter((char)('0' + sayi % 10U));
}

static void LCD_IlkEkraniYaz(uint32_t zaman)
{
    static const char baslik[] = "SAAT";
    const char *karakter;

    LCD_Git(1, (LCD_GENISLIK - (sizeof(baslik) - 1U)) / 2U);
    for (karakter = baslik; *karakter != '\0'; ++karakter)
    {
        LCD_Karakter(*karakter);
    }

    LCD_Git(SAAT_SATIRI, SAAT_SUTUNU);
    LCD_IkiRakam(zaman / SAATTE_SANIYE);
    LCD_Karakter(':');
    LCD_IkiRakam((zaman % SAATTE_SANIYE) / DAKIKADA_SANIYE);
    LCD_Karakter(':');
    LCD_IkiRakam(zaman % DAKIKADA_SANIYE);
}

static void LCD_SaatiGuncelle(uint32_t onceki, uint32_t simdiki)
{
    uint32_t saat = simdiki / SAATTE_SANIYE;
    uint32_t dakika = (simdiki % SAATTE_SANIYE) / DAKIKADA_SANIYE;
    uint32_t saniye = simdiki % DAKIKADA_SANIYE;

    if (saat != onceki / SAATTE_SANIYE)
    {
        LCD_Git(SAAT_SATIRI, SAAT_SUTUNU);
        LCD_IkiRakam(saat);
    }
    if (dakika != (onceki % SAATTE_SANIYE) / DAKIKADA_SANIYE)
    {
        LCD_Git(SAAT_SATIRI, DAKIKA_SUTUNU);
        LCD_IkiRakam(dakika);
    }
    if (saniye != onceki % DAKIKADA_SANIYE)
    {
        LCD_Git(SAAT_SATIRI, SANIYE_SUTUNU);
        LCD_IkiRakam(saniye);
    }
}

static void Timer0A_Kesme(void)
{
    uint32_t sonraki;

    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    sonraki = gun_saniyesi + 1U;
    gun_saniyesi = (sonraki == GUNDE_SANIYE) ? 0U : sonraki;
}

static void ZamanlayiciyiBaslat(void)
{
    IntMasterDisable();
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0))
    {
    }

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1U);
    TimerIntRegister(TIMER0_BASE, TIMER_A, Timer0A_Kesme);
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    IntPendClear(INT_TIMER0A);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    IntMasterEnable();
    TimerEnable(TIMER0_BASE, TIMER_A);
}

int main(void)
{
    uint32_t ekrandaki_zaman;
    uint32_t simdiki_zaman;

    /* 16 MHz kristal ve PLL ile 40 MHz sistem saati. */
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL |
                   SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB))
    {
    }
    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA);

    LCD_Baslat();
    ekrandaki_zaman = gun_saniyesi;
    LCD_IlkEkraniYaz(ekrandaki_zaman);
    ZamanlayiciyiBaslat();

    while (1)
    {
        simdiki_zaman = gun_saniyesi;
        if (simdiki_zaman != ekrandaki_zaman)
        {
            LCD_SaatiGuncelle(ekrandaki_zaman, simdiki_zaman);
            ekrandaki_zaman = simdiki_zaman;
        }
    }
}
