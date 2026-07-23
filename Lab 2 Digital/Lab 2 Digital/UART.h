/*
 * UART.h
 *
 * Created: 18/07/2026 08:34:51 p. m.
 *  Author: Angel21
 */ 

#ifndef UART_H_
#define UART_H_

#include <avr/io.h>
#include <stdint.h>

// Prototipos de funciones
void UART_Init(uint32_t baud);
void UART_TxChar(char data);
void UART_TxString(char *str);
char UART_RxChar(void);
uint8_t UART_Available(void);

#endif /* UART_H_ */
