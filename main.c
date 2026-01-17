#define F_CPU 16000000UL // 16MHz clock speed
#include <avr/io.h>
#include <util/delay.h>

void uart_init(void) {
    unsigned int baud = 103; // 9600 baud for 16MHz
    UBRR0H = (unsigned char)(baud >> 8);
    UBRR0L = (unsigned char)baud;
    UCSR0B = (1 << TXEN0); // Enable transmitter
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00); // 8-bit data format
}

void uart_transmit(char data) {
    while (!(UCSR0A & (1 << UDRE0))); // Wait for empty transmit buffer
    UDR0 = data;
}

void print_string(const char* s) {
    while (*s) uart_transmit(*s++);
}

int main(void) {
    uart_init();
    while (1) {
        print_string("Hello from the VM! \r\n");
        _delay_ms(1000);
    }
}
