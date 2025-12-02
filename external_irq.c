/*
 * File:   external_irq.c
 * Author: :Prabhath Buddhika
 *
 * Created on November 9, 2025, 8:37 PM
 */

// CONFIG
#pragma config FOSC = XT        // Oscillator Selection bits (XT oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = ON       // Power-up Timer Enable bit (PWRT enabled)
#pragma config BOREN = ON       // Brown-out Reset Enable bit (BOR enabled)
#pragma config LVP = ON         // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3/PGM pin has PGM function; low-voltage programming enabled)
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF         // Flash Program Memory Code Protection bit (Code protection off)


#include <xc.h>

void main(void) {
    TRISB |= 0b00000001;    //Make RB0 input
    PORTB = 0b00000000;     //clear PORTB
    
    TRISC = 0b00000000;     //Make PORTB output
    PORTC = 0b00000000;     //clear PORTC
    
    //configure the external interrupt
    OPTION_REG &= ~0b01000000;  //select interrupt edge to falling
    INTCON |= 0b00010000;       //set local enable for ext. interrupt
    INTCON |= 0b10000000;       //set global interrupt enable
    
    //since no other tasks are there to do wait for the interrupt 
    //using an empty loop
    while(1){}
    return;
}

void __interrupt() ext_riq(){
    INTCON &= ~0b00000010;      //clear INTF, ext. interrupt flag
    PORTC = ~PORTC;             //complement PORTC as the response to the interrupt input
}
