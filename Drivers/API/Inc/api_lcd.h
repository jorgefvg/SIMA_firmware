/** @file api_lcd.h
 *  @brief Prototipos de funciones para utilizar una pantalla LCD 20x4.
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

/* --- Definir para evitar la inclusión recursiva ----------------------------*/

#ifndef API_INC_API_LCD_H_
#define API_INC_API_LCD_H_

/* --- Cabecera C++ ----------------------------------------------------------*/

#ifdef __cplusplus
extern "C"
{
#endif

/* --- Inclusiones de archivos externos --------------------------------------*/
#include <stdio.h>
#include <stdint.h>

/* --- Definición y macros ---------------------------------------------------*/

// Definimos si es un comando o dato que queremos enviar al LCD
#define LCD_DATOS   1
#define LCD_CONTROL 0

// Dirección del LCD
#define LCD_DIRECCION (0x27 << 1)

// Líneas de la pantalla (Direcciones DDRAM)
#define LCD_LINEA_1 0x80
#define LCD_LINEA_2 0xC0
#define LCD_LINEA_3 0x94
#define LCD_LINEA_4 0xD4

// Bits de ENABLE y BACK LIGHT
#define MSK_HABILITAR (1 << 2)
#define MSK_LUZ_FONDO (1 << 3)

// Comandos del controlador HD44780
#define CMD_LIMPIAR          1
#define CMD_RETORNAR_INICIO  (1 << 1)
#define CMD_MODO_ENTRADA     (1 << 2)
#define CMD_CONTROL_PANTALLA (1 << 3)
#define CMD_DESPLAZAMIENTO   (1 << 4)
#define CMD_SET_FUNCION      (1 << 5)
#define CMD_SET_CGRAM        (1 << 6)
#define CMD_SET_DDRAM        (1 << 7)

// Flags de configuración
#define FLAG_PANTALLA_ON     (1 << 2)
#define FLAG_CURSOR_ON       (1 << 1)
#define FLAG_CURSOR_PARPADEO 1
#define FLAG_AUTOINCREMENTO  (1 << 1)
#define MODO_4_BITS          0x28

// Tiempos de espera (en milisegundos)
#define RETARDO_20MS 20
#define RETARDO_10MS 10
#define RETARDO_2MS  2
#define RETARDO_1MS  1

// Máscaras para manejo de Nibbles
#define MASCARA_NIBBLE_ALTO 0xf0
#define NIBBLE_BAJO         4

// Comandos de inicialización de la pantalla HD44780
#define CMD_INICIO_1 0x30
#define CMD_INICIO_2 0x20

    /* --- Declaraciones de tipos de datos
     * ---------------------------------------*/

    /* --- Declaraciones de variables externas
     * -----------------------------------*/

    /* --- Declaraciones de funciones externas
     * -----------------------------------*/

    /**
     * @brief Inicializa el hardware y la configuración del LCD.
     */
    void api_lcd_inicializar(void);

    /**
     * @brief  Envía una cadena de caracteres (string) al LCD.
     * @param  p_texto Puntero al array de caracteres a mostrar.
     */
    void api_lcd_escribir_texto(uint8_t * p_texto);

    /**
     * @brief  Envía un byte de datos directamente al LCD.
     * @param  dato Valor de 8 bits a enviar.
     */
    void api_lcd_enviar_dato(uint8_t dato);

    /**
     * @brief Convierte un valor numérico a ASCII y lo envía al LCD.
     * @param dato Valor numérico a convertir y enviar.
     */
    void api_lcd_enviar_ascii(uint8_t dato);

    /**
     * @brief Convierte un valor a BCD y lo envía al LCD.
     * @param dato Valor a procesar.
     */
    void api_lcd_enviar_bcd(uint8_t dato);

    /**
     * @brief Borra todo el contenido de la pantalla y regresa el cursor.
     */
    void api_lcd_limpiar(void);

    /**
     * @brief Posiciona el cursor en la línea superior (Fila 0).
     * @param columna Posición horizontal en la pantalla (0 a N).
     */
    void api_lcd_fijar_linea_superior(uint8_t columna);

    /**
     * @brief Posiciona el cursor en la línea inferior (Fila 1).
     * @param columna Posición horizontal en la pantalla (0 a N).
     */
    void api_lcd_fijar_linea_inferior(uint8_t columna);

    /**
     * @brief Posiciona el cursor en cualquier coordenada de la pantalla.
     * @param fila Posición del cursor en la fila(0 a 3).
     * @param columna Posición del cursor en la columna (0 a 20)
     */
    void api_lcd_posicion_cursor(uint8_t fila, uint8_t columna);

    /**
     * @brief Desactiva la visualización del cursor en pantalla.
     */
    void api_lcd_desactivar_cursor(void);

    /**
     * @brief Activa la visualización del cursor en pantalla.
     */
    void api_lcd_activar_cursor(void);

    /**
     * @brief Escribe un número entero en la posición actual del cursor.
     * @param valor Número entero a mostrar.
     */
    void api_lcd_escribir_entero(int valor);

    /**
     * @brief Escribe un número de punto flotante con precisión configurable.
     * @param valor Número flotante a mostrar.
     */
    void api_lcd_escribir_flotante(float valor);

    /**
     * @brief Función específica para mostrar temperatura de sensor DS18B20.
     * @param temp_x100 Valor de temperatura multiplicado por 100.
     */
    void api_lcd_escribir_temp_ds18(int16_t temp_x100);

/* --- Cierre de documentación -----------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif /* API_INC_API_LCD_H_ */
