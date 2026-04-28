/** @file api_encoder.c
 *  @brief Implementación de una api para manejo de un encoder rotatorio KY-040.
 *
 *  @note API para el manejo del encoder rotatorio de alto nivel.
 *
 * | REV | YYYY.MM.DD | Autor           | Descripción de los cambios           |
 * |-----|------------|-----------------|--------------------------------------|
 * |   1 | 2025.12.2  | Jorge Vásquez   | Versión inicial del archivo          |
 *
 *  @par Copyright:
 *  (c) 2025 Jorge Vásquez <jorgefernandov10@gmail.com>
 *  TODOS LOS DERECHOS RESERVADOS. No use, modifique o publique este archivo sin
 *  la autorización expresa del autor.
 */

/* --- Inclusiones de archivos externos --------------------------------------*/
#include "api_encoder.h"
#include "api_encoder_port.h"

/* --- Definición y macros ---------------------------------------------------*/

/* --- Declaraciones de tipos de datos internos ------------------------------*/

/* --- Definición de variables internas --------------------------------------*/

static uint8_t g_encoder_estado;
static uint8_t g_encoder_giro = NOGIRA;
static api_delay_t g_encoder_tiempo;

/* --- Definición de variables externas --------------------------------------*/

/* --- Declaraciones de funciones internas -----------------------------------*/

/* --- Definición de funciones internas --------------------------------------*/

/* --- Definición de funciones externas --------------------------------------*/

void api_encoder_inicializar(void)
{
    api_encoder_port_inicializar();
    api_delay_inicializar(&g_encoder_tiempo, API_ENCODER_DEMORA_BASE_MS);
    g_encoder_estado = INI;
}

void api_encoder_actualizar_mef(void)
{

    uint8_t estados_pines = api_encoder_port_leer_pines();
    switch (g_encoder_estado)
    {
    case INI:
        if (estados_pines == PINDT + PINCLK)
        {
            g_encoder_estado = E11;
        }
        if (estados_pines == NOENC)
        {
            g_encoder_estado = E00;
        }
        break;
    case E00:
        if (estados_pines == PINCLK)
        {
            g_encoder_estado = E01Der;
        }
        if (estados_pines == PINDT)
        {
            g_encoder_estado = E10Izq;
        }
        break;
    case E01Izq:
        if (estados_pines == PINDT + PINCLK)
        {
            g_encoder_estado = E11;
        }
        if (estados_pines == NOENC)
        {
            g_encoder_giro = IZQ;
            g_encoder_estado = E00;
        }
        break;
    case E10Der:
        if (estados_pines == NOENC)
        {
            g_encoder_giro = DER;
            g_encoder_estado = E00;
        }
        if (estados_pines == PINDT + PINCLK)
        {
            g_encoder_estado = E11;
        }
        break;

    case E01Der:
        if (estados_pines == PINDT + PINCLK)
        {
            g_encoder_giro = DER;
            g_encoder_estado = E11;
        }
        if (estados_pines == NOENC)
        {
            g_encoder_estado = E00;
        }
        break;
    case E10Izq:
        if (estados_pines == PINDT + PINCLK)
        {
            g_encoder_giro = IZQ;
            g_encoder_estado = E11;
        }
        if (estados_pines == NOENC)
        {
            g_encoder_estado = E00;
        }
        break;
    case E11:
        if (estados_pines == PINCLK)
        {
            g_encoder_estado = E01Izq;
        }
        if (estados_pines == PINDT)
        {
            g_encoder_estado = E10Der;
        }
        break;
    }
}

api_encoder_giro_t api_encoder_leer(void)
{
    uint8_t aux = 0;
    aux = g_encoder_giro;
    g_encoder_giro = NOGIRA;
    return aux;
}

/* --- Cierre de documentación -----------------------------------------------*/
