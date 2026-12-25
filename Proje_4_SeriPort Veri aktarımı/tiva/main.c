#include <stdbool.h>
#include <stdint.h>

#include "inc/hw_memmap.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"
#include "driverlib/sysctl.h"
#include "driverlib/timer.h"
#include "driverlib/uart.h"

#define LCD_PORT_BASE GPIO_PORTB_BASE
#define LCD_RS GPIO_PIN_0
#define LCD_E GPIO_PIN_1
/* LCD D4-D7 connect in order to PB4-PB7. */
#define LCD_DATA (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)
#define LCD_DATA_SHIFT 4u

static uint32_t clockHz;
static uint32_t lastTick;
static uint32_t secondsOfDay;
static char packetType;
static char payload[16];
static uint8_t payloadLength;

static void enablePeripheral(uint32_t peripheral)
{
    SysCtlPeripheralEnable(peripheral);
    while (!SysCtlPeripheralReady(peripheral)) {
    }
}

static void delayUs(uint32_t microseconds)
{
    /* SysCtlDelay takes three CPU cycles per iteration. */
    SysCtlDelay((clockHz / 1000000u * microseconds + 2u) / 3u);
}

static void lcdNibble(uint8_t nibble)
{
    GPIOPinWrite(LCD_PORT_BASE, LCD_DATA, (nibble & 0x0Fu) << LCD_DATA_SHIFT);
    delayUs(1);
    GPIOPinWrite(LCD_PORT_BASE, LCD_E, LCD_E);
    delayUs(1);
    GPIOPinWrite(LCD_PORT_BASE, LCD_E, 0);
    delayUs(1);
}

static void lcdByte(uint8_t value, bool data)
{
    GPIOPinWrite(LCD_PORT_BASE, LCD_RS, data ? LCD_RS : 0);
    lcdNibble(value >> 4);
    lcdNibble(value);
    delayUs(50);
}

static void lcdInit(void)
{
    GPIOPinTypeGPIOOutput(LCD_PORT_BASE, LCD_DATA | LCD_RS | LCD_E);
    GPIOPinWrite(LCD_PORT_BASE, LCD_DATA | LCD_RS | LCD_E, 0);

    delayUs(50000);
    lcdNibble(3);
    delayUs(5000);
    lcdNibble(3);
    delayUs(200);
    lcdNibble(3);
    delayUs(200);
    lcdNibble(2);
    delayUs(200);
    lcdByte(0x28, false);
    lcdByte(0x08, false);
    lcdByte(0x01, false);
    delayUs(2000);
    lcdByte(0x06, false);
    lcdByte(0x0C, false);
}

static void writeTwoDigits(uint8_t value)
{
    lcdByte('0' + value / 10u, true);
    lcdByte('0' + value % 10u, true);
}

static void showTime(void)
{
    const char *label = "Saat ";
    lcdByte(0x80, false);
    while (*label != '\0') {
        lcdByte(*label++, true);
    }
    writeTwoDigits(secondsOfDay / 3600u);
    lcdByte(':', true);
    writeTwoDigits(secondsOfDay / 60u % 60u);
    lcdByte(':', true);
    writeTwoDigits(secondsOfDay % 60u);
}

static int readPair(const char *digits)
{
    if (digits[0] < '0' || digits[0] > '9' ||
        digits[1] < '0' || digits[1] > '9') {
        return -1;
    }
    return (digits[0] - '0') * 10 + digits[1] - '0';
}

static void applyPacket(void)
{
    if (packetType == '*' && payloadLength > 0) {
        uint8_t column;
        lcdByte(0xC0, false);
        for (column = 0; column < sizeof(payload); ++column) {
            lcdByte(column < payloadLength ? payload[column] : ' ', true);
        }
    } else if (packetType == '#' && payloadLength == 8 &&
               payload[2] == ':' && payload[5] == ':') {
        const int hours = readPair(payload);
        const int minutes = readPair(payload + 3);
        const int seconds = readPair(payload + 6);
        if (hours >= 0 && hours < 24 && minutes >= 0 && minutes < 60 &&
            seconds >= 0 && seconds < 60) {
            secondsOfDay = hours * 3600u + minutes * 60u + seconds;
            lastTick = TimerValueGet(TIMER0_BASE, TIMER_A);
            showTime();
        }
    }
}

static void receiveByte(char value)
{
    if (value == '*' || value == '#') {
        packetType = value;
        payloadLength = 0;
    } else if (value == '\n') {
        applyPacket();
        packetType = '\0';
    } else if (packetType != '\0' && value != '\r') {
        if (payloadLength < sizeof(payload) && value >= ' ' && value <= '~') {
            payload[payloadLength++] = value;
        } else {
            packetType = '\0';
        }
    }
}

static void updateTime(void)
{
    /* Unsigned subtraction also works across a 32-bit timer wrap. */
    const uint32_t elapsed = TimerValueGet(TIMER0_BASE, TIMER_A) - lastTick;
    const uint32_t ticks = elapsed / clockHz;
    if (ticks > 0) {
        lastTick += ticks * clockHz;
        secondsOfDay = (secondsOfDay + ticks) % 86400u;
        showTime();
    }
}

int main(void)
{
    SysCtlClockSet(SYSCTL_SYSDIV_1 | SYSCTL_USE_OSC | SYSCTL_OSC_MAIN | SYSCTL_XTAL_16MHZ);
    clockHz = SysCtlClockGet();

    enablePeripheral(SYSCTL_PERIPH_GPIOA);
    enablePeripheral(SYSCTL_PERIPH_GPIOB);
    enablePeripheral(SYSCTL_PERIPH_UART0);
    enablePeripheral(SYSCTL_PERIPH_TIMER0);

    lcdInit();
    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);
    UARTClockSourceSet(UART0_BASE, UART_CLOCK_SYSTEM);
    UARTConfigSetExpClk(UART0_BASE, clockHz, 9600,
                      UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE);
    UARTFIFOEnable(UART0_BASE);

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC_UP);
    TimerLoadSet(TIMER0_BASE, TIMER_A, UINT32_MAX);
    TimerEnable(TIMER0_BASE, TIMER_A);
    lastTick = TimerValueGet(TIMER0_BASE, TIMER_A);
    showTime();

    for (;;) {
        int32_t value;
        updateTime();
        value = UARTCharGetNonBlocking(UART0_BASE);
        if (value >= 0) {
            receiveByte((char)value);
        }
    }
}
