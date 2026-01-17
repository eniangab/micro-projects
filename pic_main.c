// PIC16F876A UART Example - 9600 baud @ 16MHz
// CONFIG
#pragma config FOSC = HS        // High-speed crystal oscillator
#pragma config WDTE = OFF       // Watchdog Timer disabled
#pragma config PWRTE = ON       // Power-up Timer enabled
#pragma config BOREN = ON       // Brown-out Reset enabled
#pragma config LVP = OFF        // Low Voltage Programming disabled
#pragma config CPD = OFF        // Data EEPROM Code Protection disabled
#pragma config WRT = OFF        // Flash Program Memory Write disabled
#pragma config CP = OFF         // Flash Program Memory Code Protection disabled

#define _XTAL_FREQ 16000000     // 16MHz crystal

#include <xc.h>

void uart_init(void) {
    // Configure UART pins (RC6/TX, RC7/RX)
    TRISC6 = 0;  // TX pin as output
    TRISC7 = 1;  // RX pin as input
    
    // Configure UART
    TXSTA = 0x24;   // TXEN = 1 (Enable transmitter), BRGH = 1 (High speed mode)
    RCSTA = 0x90;   // SPEN = 1 (Serial port enable), CREN = 1 (Enable receiver)
    SPBRG = 103;    // Baud rate = 9600 @ 16MHz with BRGH=1
}

void uart_transmit(char data) {
    while (!TXIF);  // Wait for transmit buffer to be empty
    TXREG = data;   // Send data
}

void print_string(const char* s) {
    while (*s) {
        uart_transmit(*s++);
    }
}

void main(void) {
    uart_init();
    
    while (1) {
        print_string("Hello from the VM! \r\n");
        __delay_ms(1000);  // 1 second delay
    }
}
