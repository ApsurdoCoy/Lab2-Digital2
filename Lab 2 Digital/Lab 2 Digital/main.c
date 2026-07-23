/*
 * Lab 2 Digital.c
 *
 * Created: 16/07/2026 05:45:17 p. m.
 * Author : Angel21
 */ 

/*
 * Lab 2 Digital.c
 */

#define F_CPU 16000000UL // Frecuencia de 16MHz

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include <stdio.h>

// Inclusión de librerías propias
#include "LCD.h"
#include "UART.h"

// --- FUNCIONES ADC ---
void ADC_Init() {
	ADMUX = (1 << REFS0);
	ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

uint16_t ADC_Read(uint8_t channel) {
	ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);
	ADCSRA |= (1 << ADSC);
	while(ADCSRA & (1 << ADSC));
	return ADC;
}

// --- PROGRAMA PRINCIPAL ---
int main(void) {
	// Variables para el formateo de texto
	char bufferLCD_Fila1[17];
	char bufferLCD_Fila2[17];
	char bufferUART[50];
	
	// Variable para el contador S3
	int16_t contador_S3 = 0;
	
	// Inicialización de periféricos
	ADC_Init();
	LCD_Init();
	UART_Init(9600); // Inicializar comunicación serial a 9600 baudios
	
	LCD_Clear();
	
	while (1) {
		// 1. LECTURA DE POTENCIÓMETROS
		uint16_t adc_val_1 = ADC_Read(0); // Potenciómetro 1 en A0
		uint16_t adc_val_2 = ADC_Read(1); // Potenciómetro 2 en A1
		
		// 2. RECEPCIÓN UART Y CONTROL DE CONTADOR
		// Se verifica si la computadora envió algún carácter sin detener el código
		if (UART_Available()) {
			char comando = UART_RxChar();
			
			// Requisitos de la Parte 3 para el contador
			if (comando == '+') {
				contador_S3++;
				} else if (comando == '-') {
				contador_S3--;
			}
		}
		
		// 3. CÁLCULO DE VOLTAJE (Parte 1)
		uint32_t voltaje_x100 = ((uint32_t)adc_val_1 * 500) / 1023;
		uint8_t v_entera = voltaje_x100 / 100;
		uint8_t v_decimal = voltaje_x100 % 100;
		
		// 4. ACTUALIZACIÓN DE PANTALLA LCD
		// Fila 1: Se muestra el voltaje (0.00 V) y la lectura ADC (0-1023)
		sprintf(bufferLCD_Fila1, "V:%d.%02dV A:%04d", v_entera, v_decimal, adc_val_2);
		LCD_SetCursor(0, 0);
		LCD_String(bufferLCD_Fila1);
		
		// Fila 2: Se muestra el valor del contador como S3[cite: 1]
		// Se agregan espacios en blanco al final para limpiar dígitos residuales al decrementar
		sprintf(bufferLCD_Fila2, "S3: %d      ", contador_S3);
		LCD_SetCursor(1, 0);
		LCD_String(bufferLCD_Fila2);
		
		// 5. TRANSMISIÓN UART
		// Enviar mediante UART las lecturas correspondientes a los dos potenciómetros[cite: 1]
		sprintf(bufferUART, "Pot 1: %d.%02d V | Pot 2 (ADC): %04d\r\n", v_entera, v_decimal, adc_val_2);
		UART_TxString(bufferUART);
		
		// Pequeña pausa para evitar la saturación de datos en la terminal y parpadeos en LCD
		_delay_ms(200);
	}

}

