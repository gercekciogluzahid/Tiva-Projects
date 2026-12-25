#include <stdint.h>

#define SYSCTL_RCGCGPIO_R   (*((volatile uint32_t *)0x400FE608))
#define SYSCTL_PRGPIO_R     (*((volatile uint32_t *)0x400FEA08))

#define redlight   (1u << 1)
#define bluelight  (1u << 2)
#define greenlight (1u << 3)
#define magenta  ( redlight | bluelight )
#define yellow   ( redlight | greenlight )
#define cyan     ( bluelight | greenlight )
#define white    (bluelight | redlight| greenlight)

#define GPIO_PORTF_DIR_R    (*((volatile uint32_t *)0x40025400))
#define GPIO_PORTF_DEN_R    (*((volatile uint32_t *)0x4002551C))
#define GPIO_PORTF_DATA_R   (*((volatile uint32_t *)0x400253FC))

void delay(volatile uint32_t time)
{
    while(time--)
    {
    }
}
void RGB (uint32_t renk)
{
    GPIO_PORTF_DATA_R |= renk ;
    delay(450000);
    GPIO_PORTF_DATA_R &= ~ renk ;

 }

int main(void)
{
    SYSCTL_RCGCGPIO_R |= (1U << 5);


    while ((SYSCTL_PRGPIO_R & (1U << 5)) == 0)
    {

    }

    GPIO_PORTF_DIR_R |= redlight;
    GPIO_PORTF_DIR_R |= bluelight;
    GPIO_PORTF_DIR_R |= greenlight;

    GPIO_PORTF_DEN_R |= redlight;
    GPIO_PORTF_DEN_R |= bluelight;
    GPIO_PORTF_DEN_R |= greenlight;


    while (1)
    {
        RGB(white);
        RGB(redlight);
        RGB(magenta);
        RGB(bluelight);
        RGB(cyan);
        RGB(greenlight);
        RGB(yellow);

    }
}
