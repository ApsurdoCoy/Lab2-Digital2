/*
 * LCD.h
 *
 * Created: 16/07/2026 06:14:52 p. m.
 *  Author: Angel21
 */ 
#ifndef LCD_H_
#define LCD_H_

#include <avr/io.h>
#include <util/delay.h>

// Definición de pines de control 
// D10 (PB2) y EN en D11 (PB3)
#define LCD_CTRL_PORT PORTB
#define LCD_CTRL_DDR  DDRB
#define RS PB2
#define EN PB3

// funciones
void LCD_Command(unsigned char cmnd);
void LCD_Char(unsigned char data);
void LCD_Init(void);
void LCD_String(char *str);
void LCD_SetCursor(unsigned char row, unsigned char pos);
void LCD_Clear(void);

#endif /* LCD_H_ */