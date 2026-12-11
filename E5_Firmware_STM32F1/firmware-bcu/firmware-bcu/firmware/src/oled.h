/*
 * oled.h - Funciones de la pantalla OLED que se pueden usar desde main.c
 *
 * Este archivo solo DECLARA las funciones (nombre y parámetros).
 * El código de cada una está en oled.c.
 */
#ifndef OLED_H
#define OLED_H

#include <stdint.h>

#define DIRECCION_OLED  0x3C    /* dirección I2C del SSD1306 (o 0x3D) */

void configurar_oled(void);                       /* I2C1 + encendido de la pantalla */
void oled_limpiar(void);                          /* borra todo                      */
void oled_escribir(int fila, const char *texto);  /* fila 0-7, máx. 21 caracteres    */
void oled_actualizar(void);                       /* envía la memoria a la pantalla  */

#endif
