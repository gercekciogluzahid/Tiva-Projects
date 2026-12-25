#include <stdbool.h>
#include <stdint.h>

#include "inc/hw_memmap.h"
#include "driverlib/adc.h"
#include "driverlib/gpio.h"
#include "driverlib/interrupt.h"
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

#define LM35_GPIO_BASE GPIO_PORTE_BASE
#define LM35_GPIO_PIN GPIO_PIN_3
#define LM35_ADC_BASE ADC0_BASE
#define LM35_ADC_CHANNEL ADC_CTL_CH0
#define LM35_ADC_SEQUENCE 3u
#define ADC_REFERENCE_MV 3300u
#define LM35_CALIBRATION_DIVISOR 2u

static uint32_t clockHz;
static volatile uint32_t timerTicks;
static uint32_t lastTick;
static uint32_t temperatureTenths;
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
    lcdByte(0x28, false); /* 4 bit, two lines, 5x8 font. */
    lcdByte(0x08, false); /* Display off while clearing. */
    lcdByte(0x01, false);
    delayUs(2000);
    lcdByte(0x06, false); /* Advance cursor after each character. */
    lcdByte(0x0C, false); /* Display on, cursor hidden. */
}

static void writeTwoDigits(uint8_t value)
{
    lcdByte('0' + value / 10u, true);
    lcdByte('0' + value % 10u, true);
}

static uint32_t readTemperature(void)
{
    uint32_t sample;
    const uint32_t conversionDivisor = 4096u * LM35_CALIBRATION_DIVISOR;

    ADCIntClear(LM35_ADC_BASE, LM35_ADC_SEQUENCE);
    ADCProcessorTrigger(LM35_ADC_BASE, LM35_ADC_SEQUENCE);
    while (!ADCIntStatus(LM35_ADC_BASE, LM35_ADC_SEQUENCE, false)) {
    }
    ADCSequenceDataGet(LM35_ADC_BASE, LM35_ADC_SEQUENCE, &sample);

    /* LM35: 10 mV per degree C, so millivolts equal tenths of a degree. */
    return (sample * ADC_REFERENCE_MV + conversionDivisor / 2u) / conversionDivisor;
}

static void initTemperatureSensor(void)
{
    enablePeripheral(SYSCTL_PERIPH_GPIOE);
    enablePeripheral(SYSCTL_PERIPH_ADC0);
    GPIOPinTypeADC(LM35_GPIO_BASE, LM35_GPIO_PIN);
    ADCSequenceDisable(LM35_ADC_BASE, LM35_ADC_SEQUENCE);
    ADCSequenceConfigure(LM35_ADC_BASE, LM35_ADC_SEQUENCE, ADC_TRIGGER_PROCESSOR, 0);
    ADCSequenceStepConfigure(LM35_ADC_BASE, LM35_ADC_SEQUENCE, 0,
                             LM35_ADC_CHANNEL | ADC_CTL_IE | ADC_CTL_END);
    ADCSequenceEnable(LM35_ADC_BASE, LM35_ADC_SEQUENCE);
}

static void formatTemperature(char text[5])
{
    const uint32_t degrees = temperatureTenths / 10u;

    text[0] = degrees >= 100u ? '0' + degrees / 100u : ' ';
    text[1] = degrees >= 10u ? '0' + degrees / 10u % 10u : ' ';
    text[2] = '0' + degrees % 10u;
    text[3] = '.';
    text[4] = '0' + temperatureTenths % 10u;
}

static void sendTemperature(void)
{
    char text[5];
    uint8_t i;

    formatTemperature(text);
    UARTCharPut(UART0_BASE, 'T');
    UARTCharPut(UART0_BASE, ':');
    for (i = 0; i < sizeof(text); ++i) {
        if (text[i] != ' ') {
            UARTCharPut(UART0_BASE, text[i]);
        }
    }
    UARTCharPut(UART0_BASE, '\n');
}

static void showTime(void)
{
    char temperature[5];
    uint8_t i;

    formatTemperature(temperature);
    lcdByte(0x80, false);
    writeTwoDigits(secondsOfDay / 3600u);
    lcdByte(':', true);
    writeTwoDigits(secondsOfDay / 60u % 60u);
    lcdByte(':', true);
    writeTwoDigits(secondsOfDay % 60u);
    lcdByte(' ', true);
    for (i = 0; i < sizeof(temperature); ++i) {
        lcdByte(temperature[i], true);
    }
    lcdByte(' ', true);
    lcdByte('C', true);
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
            lastTick = timerTicks;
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

static void timer0Interrupt(void)
{
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    ++timerTicks;
}

static void updateTime(void)
{
    const uint32_t now = timerTicks;
    const uint32_t ticks = now - lastTick;
    if (ticks > 0) {
        lastTick = now;
        secondsOfDay = (secondsOfDay + ticks % 86400u) % 86400u;
        temperatureTenths = readTemperature();
        showTime();
        sendTemperature();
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
    initTemperatureSensor();
    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);
    UARTClockSourceSet(UART0_BASE, UART_CLOCK_SYSTEM);
    UARTConfigSetExpClk(UART0_BASE, clockHz, 9600,
                      UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE);
    UARTFIFOEnable(UART0_BASE);

    temperatureTenths = readTemperature();
    showTime();

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, clockHz - 1u);
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    TimerIntRegister(TIMER0_BASE, TIMER_A, timer0Interrupt);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    TimerEnable(TIMER0_BASE, TIMER_A);
    IntMasterEnable();

    for (;;) {
        int32_t value;
        updateTime();
        value = UARTCharGetNonBlocking(UART0_BASE);
        if (value >= 0) {
            receiveByte((char)value);
        }
    }
}
