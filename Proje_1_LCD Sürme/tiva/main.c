#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "inc/hw_memmap.h"
#include "driverlib/gpio.h"         // Pin configurasyonu
#include "driverlib/sysctl.h"       // Clock

#define LCD_PORT  GPIO_PORTB_BASE
#define LCD_RS    GPIO_PIN_0       // RS pini komut veya karakter secimi
#define LCD_E     GPIO_PIN_1       // PB1: LCD'ye veri alma darbesi
#define LCD_DATA  (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

#define LCD_GENISLIK 16

static void bekle_us(uint32_t us)
{
    // SysCtlDelay'in bir turu uc saat cevrimi surer.

    SysCtlDelay((SysCtlClockGet() / 3000000U) * us);
}

static void bekle_ms(uint32_t ms)
{

    SysCtlDelay((SysCtlClockGet() / 3000U) * ms);
}

void LCD_Yarim(uint8_t veri)
{
    // 0xF0 maskesi ust dort biti birakir, alt dort biti sifirlar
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

    // RW toprağa bagli. LCD'nin islemi bitirip bitirmedigini okumak yerine komuttan sonra bekliyoruz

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
    uint8_t veri = (uint8_t)c;              // Harfin kodunu bir bayta alır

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

void LCD_Yazi(const char *metin)
{
    while (*metin != '\0')                 // Metnin sonuna gelene kadar devam et
    {
        LCD_Karakter(*metin);              // Su an baktigim karakteri yaz
        metin++;                          // Bir sonraki karaktere gec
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

static void LCD_Ortala(uint8_t satir, const char *metin)
{
    size_t uzunluk = strlen(metin);       // Metindeki karakter sayisini bulur

    if (uzunluk <= LCD_GENISLIK)         // Metin 16 karaktere sigiyorsa yazar
    {
        // Bos kalan sutunlarin yarisini metnin soluna birak.
        uint8_t baslangic = (uint8_t)((LCD_GENISLIK - uzunluk) / 2);

        LCD_Git(satir, baslangic);        // Imleci hesaplanan yere goturur
        LCD_Yazi(metin);                  // Metni oradan baslayarak yaz
    }
}

static void LCD_Kayan_Yazi(const char *metin)
{
    int uzunluk = (int)strlen(metin);     // Metin kac karakter.
    int konum;                           // Metnin ilk harfinin ekrandaki yeri
    int sutun;                           // Su anda yazdigim ekran sutunu
    int harf;                            // O sutuna denk gelen harfin sirasi


    // Ilk harf en sagdan girer. Her turda bir sutun sola kayar.
    // Konum eksi olunca metnin basi sol kenarin disina cikmis olur.
    for (konum = LCD_GENISLIK - 1; konum >= -uzunluk; konum--)
    {
        LCD_Git(2, 0);                    // Her yeni kareye ikinci satirin basindan basla.

        for (sutun = 0; sutun < LCD_GENISLIK; sutun++)
        {
            harf = sutun - konum;       // Bu sutuna metnin hangi harfi gelecek.

            if (harf >= 0 && harf < uzunluk)
            {
                LCD_Karakter(metin[harf]); // Harf varsa onu yaz.
            }
            else
            {
                LCD_Karakter(' ');        // Harf yoksa eski goruntuyu boslukla sil.
            }
        }

        bekle_ms(200);
    }
}

int main(void)
{
    const char ad_soyad[] = "M.Z.GERCEKCIOGLU"; // Birinci satir.
    const char ogrenci_no[] = "B220100049";   // Ikinci satir.

    // 16 MHz kristal ve PLL ile sistem saatini 40 MHz'e ayarla.
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL |
                   SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB); // Port B'yi etkinlestir.

    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB))
    {
        // Port B hazir olana kadar burada bekle.
    }

    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA);
                                             // LCD'ye giden pinleri cikis yap.
    LCD_Baslat();                            // LCD'nin ilk ayarlarini yap.

    LCD_Ortala(1, ad_soyad);                 // Adi birinci satira ortala.
    LCD_Ortala(2, ogrenci_no);               // Numarayi ikinci satira ortala.
    bekle_ms(3000);                          // Ad ve numara 3 saniye gorunsun.
    LCD_Temizle();                           // Kayan yazidan once ekrani sil.

    LCD_Kayan_Yazi("MIKROISLEMCI");           // Yaziyi bir kez sagdan sola gecir.

    // Ilk turdan sonra imlec ve ekran kaydirma komutlarini goster.
    LCD_Git(2, 2);                           // Ikinci satir, soldan ucuncu goz.
    LCD_Yazi("MIKROISLEMCI");

    LCD_Komut(0x0E);                        // Imleci goster.
    bekle_ms(600);
    LCD_Komut(0x0C);                        // Imleci gizle.

    LCD_Komut(0x18);                        // LCD goruntusunu bir adim sola kaydir.
    bekle_ms(600);
    LCD_Komut(0x1C);                        // Goruntuyu bir adim saga kaydir.
    bekle_ms(600);
    LCD_Temizle();

    while (1)
    {
        LCD_Kayan_Yazi("MIKROISLEMCI");       // Kayan yaziyi surekli tekrar et.
    }
}
