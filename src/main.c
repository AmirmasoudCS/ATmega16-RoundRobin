#define F_CPU 8000000UL

#include <avr/io.h>

int main(void)
{
    DDRA = 0xFF;

    while (1)
    {
        PORTA = 0xFF;
    }

    return 0;
}