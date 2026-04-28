/** @file api_lcd.c
 *  @brief Implementación de una api para manejo de un LCD 20x4.
 *
 *  @note API para el manejo del LCD de alto nivel.
 *
 * | REV | YYYY.MM.DD | Autor           | Descripción de los cambios           |
 * |-----|------------|-----------------|--------------------------------------|
 * |   1 | 2025.12.2  | Jorge Vásquez   | Versión inicial del archivo          |
 * |   2 | 2026.03.3  | Jorge Vásquez   | Se adaptó el código para manejo      |
 * |     |            |                 | de pantallas LCD 16X2 o 20X4         |
 *
 *  @par Copyright:
 *  (c) 2025 Jorge Vásquez <jorgefernandov10@gmail.com>
 *  TODOS LOS DERECHOS RESERVADOS. No use, modifique o publique este archivo sin
 *  la autorización expresa del autor.
 */

/* --- Inclusiones de archivos externos --------------------------------------*/
#include "api_lcd.h"
#include "api_lcd_port.h"
#include "api_delay.h"
#include <stdlib.h>
#include <stdbool.h>

/* --- Definición y macros ---------------------------------------------------*/

/* --- Declaraciones de tipos de datos internos ------------------------------*/

/* --- Definición de variables internas --------------------------------------*/

static const uint8_t API_LCD_COMANDOS_INICIALIZACION[] = {
    MODO_4_BITS,
    CMD_CONTROL_PANTALLA,
    CMD_RETORNAR_INICIO,
    CMD_MODO_ENTRADA + FLAG_AUTOINCREMENTO,
    CMD_CONTROL_PANTALLA + FLAG_PANTALLA_ON,
    CMD_LIMPIAR};

/* --- Definición de variables externas --------------------------------------*/

/* --- Declaraciones de funciones internas -----------------------------------*/

/**
 * @brief Envía un comando de control al controlador del LCD.
 * @param comando Valor del comando a ejecutar.
 */
static void enviar_control(uint8_t comando);

/**
 * @brief Envía 4 bits físicos a través de la interfaz (I2C/Paralelo).
 * @param valor Valor de 4 bits a enviar.
 * @param b_tipo true para LCD_DATOS, false para LCD_CONTROL.
 */
static void enviar_4_bits(uint8_t valor, bool b_tipo);

/**
 * @brief Divide un byte en dos nibbles para su envío en modo 4 bits.
 * @param valor Byte completo a enviar.
 * @param b_tipo true para LCD_DATOS, false para LCD_CONTROL.
 */
static void enviar_8_bits(uint8_t valor, bool b_tipo);

/* --- Definición de funciones internas --------------------------------------*/

static void enviar_4_bits(uint8_t valor, bool b_tipo)
{
    api_lcd_port_escribir_byte(valor + b_tipo + MSK_HABILITAR + MSK_LUZ_FONDO);
    api_lcd_port_retardo(RETARDO_1MS);
    api_lcd_port_escribir_byte(valor + b_tipo + MSK_LUZ_FONDO);
    api_lcd_port_retardo(RETARDO_1MS);
}

static void enviar_8_bits(uint8_t valor, bool b_tipo)
{
    enviar_4_bits(valor & MASCARA_NIBBLE_ALTO, b_tipo);
    enviar_4_bits(valor << NIBBLE_BAJO, b_tipo);
}

static void enviar_control(uint8_t comando)
{
    enviar_8_bits(comando, LCD_CONTROL);
}

/* --- Definición de funciones externas --------------------------------------*/

void api_lcd_inicializar(void)
{
    api_lcd_port_retardo(RETARDO_20MS);
    enviar_4_bits(CMD_INICIO_1, LCD_CONTROL);
    api_lcd_port_retardo(RETARDO_10MS);
    enviar_4_bits(CMD_INICIO_1, LCD_CONTROL);
    api_lcd_port_retardo(RETARDO_1MS);
    enviar_4_bits(CMD_INICIO_1, LCD_CONTROL);
    enviar_4_bits(CMD_INICIO_2, LCD_CONTROL);

    for (uint8_t i = 0; i < sizeof(API_LCD_COMANDOS_INICIALIZACION); i++)
    {
        enviar_control(API_LCD_COMANDOS_INICIALIZACION[i]);
    }
    api_lcd_port_retardo(RETARDO_2MS);
}

void api_lcd_enviar_dato(uint8_t dato)
{
    enviar_8_bits(dato, LCD_DATOS);
}

void api_lcd_enviar_ascii(uint8_t dato)
{
    enviar_8_bits(dato + '0', LCD_DATOS);
}

void api_lcd_enviar_bcd(uint8_t dato)
{
    api_lcd_enviar_ascii(((dato & 0xF0) >> 4));
    api_lcd_enviar_ascii(dato & 0x0F);
}

void api_lcd_escribir_texto(uint8_t * p_texto)
{
    while (*p_texto)
    {
        api_lcd_enviar_dato(*p_texto++);
    }
}

void api_lcd_limpiar(void)
{
    enviar_control(CMD_LIMPIAR);
    api_lcd_port_retardo(RETARDO_2MS);
}

void api_lcd_fijar_linea_superior(uint8_t columna)
{
    enviar_control(LCD_LINEA_1 + columna);
}

void api_lcd_fijar_linea_inferior(uint8_t columna)
{
    enviar_control(LCD_LINEA_2 + columna);
}

void api_lcd_posicion_cursor(uint8_t fila, uint8_t columna)
{
    uint8_t direccion;
    switch (fila)
    {
    case 0:
        direccion = LCD_LINEA_1 + columna;
        break;
    case 1:
        direccion = LCD_LINEA_2 + columna;
        break;
    case 2:
        direccion = LCD_LINEA_3 + columna;
        break;
    case 3:
        direccion = LCD_LINEA_4 + columna;
        break;
    default:
        direccion = LCD_LINEA_1 + columna;
        break;
    }
    enviar_control(direccion);
}

void api_lcd_desactivar_cursor(void)
{
    enviar_control(CMD_CONTROL_PANTALLA + FLAG_PANTALLA_ON);
}

void api_lcd_activar_cursor(void)
{
    enviar_control(CMD_CONTROL_PANTALLA + FLAG_CURSOR_ON + FLAG_PANTALLA_ON +
                   FLAG_CURSOR_PARPADEO);
}

void api_lcd_escribir_entero(int valor)
{
    char buffer[16];
    sprintf(buffer, "%d", valor);

    /* Barr-C 1.6: Se castea char* a uint8_t* para compatibilidad con la firma
     * de la función api_lcd_escribir_texto; el contenido de buffer es ASCII
     * estándar. */
    api_lcd_escribir_texto((uint8_t *)buffer);
}

void api_lcd_escribir_flotante(float valor)
{
    /* Barr-C 1.6: Se castea float a int para extraer la parte entera del
     * número; la pérdida de precisión es intencionada para el formateo. */
    int entero = (int)valor;

    /* Barr-C 1.6: Se castea el resultado de la operación flotante a int para
     * obtener los dos dígitos decimales como un valor entero. */
    int decimal = (int)((valor - entero) * 100);

    if (decimal < 0)
    {
        decimal = -decimal;
    }

    char buffer[20];

    sprintf(buffer, "%d.%02d", entero, decimal);

    /* Barr-C 1.6: Conversión de buffer de caracteres a puntero de enteros
     * sin signo para envío al driver del LCD. */
    api_lcd_escribir_texto((uint8_t *)buffer);
}

void api_lcd_escribir_temp_ds18(int16_t temp_x100)
{
    char buffer[20];

    int entero = temp_x100 / 100;
    int decimal = abs(temp_x100 % 100);

    sprintf(buffer, "%d.%02d", entero, decimal);

    /* Barr-C 1.6: Se convierte el buffer local a uint8_t* para cumplir con el
     * prototipo de la función de salida. */
    api_lcd_escribir_texto((uint8_t *)buffer);
}

/* --- Cierre de documentación -----------------------------------------------*/
