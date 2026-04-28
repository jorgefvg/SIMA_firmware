/** @file api_debounce.c
 *  @brief Implementacion del antirebote(debounce).
 *
 * | REV | YYYY.MM.DD | Autor           | Descripción de los cambios           |
 * |-----|------------|-----------------|--------------------------------------|
 * |   1 | 2025.11.14 | Jorge Vásquez   | Versión inicial del archivo          |
 *
 *  @par Copyright:
 *  (c) 2025 Jorge Vásquez <jorgefernandov10@gmail.com>
 *  TODOS LOS DERECHOS RESERVADOS. No use, modifique o publique este archivo sin
 *  la autorización expresa del autor.
 */

/* --- Inclusiones de archivos externos --------------------------------------*/
#include "api_debounce.h"
#include "api_delay.h"
#include "api_encoder_port.h"

/* --- Definición y macros ---------------------------------------------------*/

/* --- Declaraciones de tipos de datos internos ------------------------------*/
/**
 * @brief  Estados internos de la Máquina de Estados Finitos (MEF)
 */
typedef enum
{
    BUTTON_UP,
    BUTTON_FALLING,
    BUTTON_DOWN,
    BUTTON_RAISING,
} api_debounce_estado_mef_t;

/* --- Definición de variables internas --------------------------------------*/
static api_debounce_estado_mef_t g_estado;
static api_delay_t g_retardo_base, g_retardo_largo;
static uint8_t g_boton = false;

/* --- Definición de variables externas --------------------------------------*/

/* --- Declaraciones de funciones internas -----------------------------------*/

/* --- Definición de funciones internas --------------------------------------*/

/* --- Definición de funciones externas --------------------------------------*/

void api_debounce_inicializar_mef(void)
{
    api_delay_inicializar(&g_retardo_base, API_DEBOUNCE_TIEMPO_BASE_MS);
    api_delay_inicializar(&g_retardo_largo, API_DEBOUNCE_TIEMPO_LARGO_MS);

    g_estado = BUTTON_UP;
    g_boton = SUELTO;
}

void api_debounce_actualizar_mef(void)
{
    switch (g_estado)
    {
    case (BUTTON_UP):
        if (api_encoder_port_leer_pulsador() == true)
        {
            g_estado = BUTTON_FALLING;
            api_delay_leer(&g_retardo_base);
        }
        break;
    case (BUTTON_FALLING):
        if (api_delay_leer(&g_retardo_base))
        {
            if (api_encoder_port_leer_pulsador() == false)
            {
                g_estado = BUTTON_UP;
            }
            else
            {
                g_estado = BUTTON_DOWN;
                api_delay_leer(&g_retardo_largo);
            }
        }
        break;
    case (BUTTON_DOWN):
        if (api_encoder_port_leer_pulsador() == false)
        {
            g_estado = BUTTON_RAISING;
            api_delay_leer(&g_retardo_base);
        }
        if (api_delay_leer(&g_retardo_largo))
        {
            g_boton = PRES_LARGO_TIEMPO;
        }
        break;
    case (BUTTON_RAISING):
        if (api_delay_leer(&g_retardo_base))
        {
            if (api_encoder_port_leer_pulsador() == true)
            {
                g_estado = BUTTON_DOWN;
            }
            else
            {
                if (g_boton != PRES_LARGO_TIEMPO)
                {
                    g_boton = PRESIONADO;
                }
                else
                {
                    g_boton = SUELTO;
                }
                g_estado = BUTTON_UP;
            }
        }
        break;
    }
}

api_debounce_estado_boton_t api_debounce_leer_boton(void)
{

    if (g_boton == PRESIONADO)
    {
        g_boton = SUELTO;
        return PRESIONADO;
    }
    if (g_boton == PRES_LARGO_TIEMPO)
    {
        return PRES_LARGO_TIEMPO;
    }

    return SUELTO;
}

/* --- Cierre de documentación -----------------------------------------------*/
