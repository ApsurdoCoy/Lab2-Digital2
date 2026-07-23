/*
 * UART.c
 *
 * Created: 18/07/2026 08:35:17 p. m.
 *  Author: Angel21
 */ 
#include "UART.h"

//definir la frecuencia del CPU para que el cálculo de baudios sea exacto
#define F_CPU 16000000UL

void UART_Init(uint32_t baud) {
	// 1. Calcular el valor para el registro UBRR (Baud Rate Register)
	uint16_t ubrr = (F_CPU / 16 / baud) - 1;
	
	// Asignar los valores calculados a los registros alto y bajo
	UBRR0H = (unsigned char)(ubrr >> 8);
	UBRR0L = (unsigned char)ubrr;
	
	// 2. Habilitar el transmisor (TXEN0) y el receptor (RXEN0)
	UCSR0B = (1 << RXEN0) | (1 << TXEN0);
	
	// 3. Configurar el formato del frame: 8 bits de datos, 1 bit de parada
	UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void UART_TxChar(char data) {
	// Esperar a que el buffer de transmisión esté vacío (Data Register Empty)
	while (!(UCSR0A & (1 << UDRE0)));
	
	// Cargar el dato en el registro para enviarlo
	UDR0 = data;
}

void UART_TxString(char *str) {
	int i = 0;
	// Transmitir carácter por carácter hasta encontrar el nulo de terminación
	while (str[i] != '\0') {
		UART_TxChar(str[i]);
		i++;
	}
}

char UART_RxChar(void) {
	// Esperar hasta que un dato haya sido recibido (Receive Complete)
	while (!(UCSR0A & (1 << RXC0)));
	
	// Retornar el dato leído del registro
	return UDR0;
}

uint8_t UART_Available(void) {
	// Retorna verdadero (diferente de 0) si hay un dato sin leer en el buffer de recepción
	return (UCSR0A & (1 << RXC0));
}