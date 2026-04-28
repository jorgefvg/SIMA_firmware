/** @file api_confort_termico.c
 *  @brief Implementacion del modelo de ia.
 *
 * Implementacion del modelo de ia para la prediccion de la temperatura de
 * confort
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
#include "api_confort_termico.h"
#include "network.h"
#include "network_data.h"
#include "ai_platform.h"
#include "main.h"
#include "api_lcd.h"

/* --- Definición y macros ---------------------------------------------------*/
#define INPUT_SIZE  9
#define OUTPUT_SIZE 1

/* --- Declaraciones de tipos de datos internos ------------------------------*/
static ai_handle network = AI_HANDLE_NULL;
AI_ALIGNED(4) static ai_u8 activations[AI_NETWORK_DATA_ACTIVATIONS_SIZE];

AI_ALIGNED(4) static float in_data[INPUT_SIZE];
AI_ALIGNED(4) static float out_data[OUTPUT_SIZE];

ai_buffer * ai_input;
ai_buffer * ai_output;

/* --- Definición de variables internas --------------------------------------*/
// Variables para almacenar las selecciones del usuario
tipo_refrigeracion_t g_cooling_confort_sel = AIR_CONDITIONED;
tipo_region_t g_region_confort_sel = AMERICAS;

/* --- Definición de variables externas --------------------------------------*/

/* --- Declaraciones de funciones internas -----------------------------------*/

/* --- Definición de funciones internas --------------------------------------*/

/* --- Definición de funciones externas --------------------------------------*/

void api_confort_termico_inicializar(void)
{
    ai_error err;
    const ai_handle act_addr[] = {activations};

    err = ai_network_create_and_init(&network, act_addr, NULL);

    if (err.type != AI_ERROR_NONE)
    {
        Error_Handler();
    }

    ai_input = ai_network_inputs_get(network, NULL);
    ai_output = ai_network_outputs_get(network, NULL);
}

void api_confort_termico_preparar_input(float t_out,
                                        tipo_refrigeracion_t cooling,
                                        tipo_region_t region)
{
    // Temperatura
    in_data[0] = t_out;

    // Cooling (3)
    in_data[1] = (cooling == AIR_CONDITIONED) ? 1.0f : 0.0f;
    in_data[2] = (cooling == MIXED_MODE) ? 1.0f : 0.0f;
    in_data[3] = (cooling == NATURALLY_VENTILATED) ? 1.0f : 0.0f;

    // Región (5)
    in_data[4] = (region == AFRICA) ? 1.0f : 0.0f;
    in_data[5] = (region == AMERICAS) ? 1.0f : 0.0f;
    in_data[6] = (region == ASIA) ? 1.0f : 0.0f;
    in_data[7] = (region == EUROPE) ? 1.0f : 0.0f;
    in_data[8] = (region == OCEANIA) ? 1.0f : 0.0f;
}

void api_confort_termico_inferencia(float * in_data, float * out_data)
{
    ai_i32 nbatch;

    ai_input[0].data = AI_HANDLE_PTR(in_data);
    ai_output[0].data = AI_HANDLE_PTR(out_data);

    nbatch = ai_network_run(network, ai_input, ai_output);

    if (nbatch != 1)
    {
        Error_Handler();
    }
}

void api_confort_termico_prediccion(float t_out)
{

    api_confort_termico_preparar_input(t_out, g_cooling_confort_sel,
                                       g_region_confort_sel);

    api_confort_termico_inferencia(in_data, out_data);

    float neutral_temp_pred = out_data[0];

    api_lcd_posicion_cursor(0, 14);
    api_lcd_escribir_texto((uint8_t *)"Tconf:");

    api_lcd_posicion_cursor(1, 13);
    api_lcd_escribir_flotante(neutral_temp_pred);
    api_lcd_enviar_dato(API_CONFORT_TERMICO_SIMBOLO_GRADOS);
    api_lcd_enviar_dato('C');
}

void api_confort_termico_prediccion_fahrenheit(float t_out)
{

    api_confort_termico_preparar_input(t_out, g_cooling_confort_sel,
                                       g_region_confort_sel);

    api_confort_termico_inferencia(in_data, out_data);

    float neutral_temp_pred = out_data[0];

    float temp_f = (neutral_temp_pred * 9.0f / 5.0f) + 32.0f;

    api_lcd_posicion_cursor(0, 14);
    api_lcd_escribir_texto((uint8_t *)"Tconf:");

    api_lcd_posicion_cursor(1, 13);
    api_lcd_escribir_flotante(temp_f);
    api_lcd_enviar_dato(API_CONFORT_TERMICO_SIMBOLO_GRADOS);
    api_lcd_enviar_dato('F');
}

void api_confort_termico_poner_valor_cooling(tipo_refrigeracion_t g_cooling_sel)
{
    g_cooling_confort_sel = g_cooling_sel;
}

void api_confort_termico_poner_valor_region(tipo_region_t g_region_sel)
{
    g_region_confort_sel = g_region_sel;
}

/* --- Cierre de documentación -----------------------------------------------*/
