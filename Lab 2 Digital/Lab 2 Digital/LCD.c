/*
 * LCD.c
 *
 * Created: 16/07/2026 06:14:05 p. m.
 *  Author: Angel21
 */ 
#include "LCD.h"

// Función auxiliar para enviar 8 bits divididos entre PORTD (D2-D7) y PORTB (D8-D9)
void LCD_Port(unsigned char data) {
	// Los pines D0-D5 de la LCD van a D2-D7 de Arduino (PD2-PD7)
	PORTD = (PORTD & 0x03) | (data << 2);
	
	// Los pines D6-D7 de la LCD van a D8-D9 de Arduino (PB0-PB1)
	PORTB = (PORTB & 0xFC) | ((data >> 6) & 0x03);
}

void LCD_Command(unsigned char cmnd) {
	LCD_Port(cmnd);
	LCD_CTRL_PORT &= ~(1 << RS); // RS = 0 para comandos
	LCD_CTRL_PORT |= (1 << EN);  // EN = 1
	_delay_us(1);
	LCD_CTRL_PORT &= ~(1 << EN); // EN = 0
	_delay_ms(2);
}

void LCD_Char(unsigned char data) {
	LCD_Port(data);
	LCD_CTRL_PORT |= (1 << RS);  // RS = 1 para datos
	LCD_CTRL_PORT |= (1 << EN);  // EN = 1
	_delay_us(1);
	LCD_CTRL_PORT &= ~(1 << EN); // EN = 0
	_delay_ms(2);
}

void LCD_Init(void) {
	// Configurar pines de datos como salida (PD2-PD7 y PB0-PB1)
	DDRD |= 0xFC;
	DDRB |= 0x03;
	
	// Configurar pines de control como salida
	LCD_CTRL_DDR |= (1 << RS) | (1 << EN);
	
	_delay_ms(20); // Espera de estabilización de energía
	
	// Secuencia de inicialización según listado de comandos
	LCD_Command(0x38); // 8-bit mode, 2 líneas, 5x7 formato
	LCD_Command(0x0C); // Display ON, Cursor OFF
	LCD_Command(0x06); // Modo de entrada: incrementar cursor
	LCD_Command(0x01); // Limpiar pantalla
	_delay_ms(2);
}

void LCD_String(char *str) {
	int i;
	for(i=0; str[i]!=0; i++) {
		LCD_Char(str[i]);
	}
}

void LCD_SetCursor(unsigned char row, unsigned char pos) {
	if (row == 0 && pos < 16)
	LCD_Command((pos & 0x0F) | 0x80); // Fila 1
	else if (row == 1 && pos < 16)
	LCD_Command((pos & 0x0F) | 0xC0); // Fila 2
}

void LCD_Clear(void) {
	LCD_Command(0x01); // Clear display[cite: 1]
	_delay_ms(2);
}