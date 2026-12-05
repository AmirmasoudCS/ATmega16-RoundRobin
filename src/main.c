#define F_CPU 8000000UL

#include <avr/io.h>

int main(void)
{
    DDRA = 0x07;

    while (1)
    {
        PORTA = 0x07;
    }

    return 0;
}