/** @file api_ds18b20.c
 *  @brief Implementacion del sensor ds18b20.
 *
 * @note API para el manejo del sensor ds18b20 de alto nivel.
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
#include "api_ds18b20.h"
#include "api_ds18b20_port.h"
#include "api_lcd.h"
#include "libs_onewire.h"
#include "tim.h"
#include "api_confort_termico.h"
#include <stdbool.h>

/* --- Definición y macros ---------------------------------------------------*/
static api_ds18b20_t g_ds18b20;
static uint8_t g_estado_ds18b20 = 0;
/* --- Declaraciones de tipos de datos internos ------------------------------*/

/* --- Definición de variables internas --------------------------------------*/

/* --- Definición de variables externas --------------------------------------*/

/* --- Declaraciones de funciones internas -----------------------------------*/
/**
 * @brief Callbacks privado.
 */
static void ds18_tim_cb(TIM_HandleTypeDef * htim);

/* --- Definición de funciones internas --------------------------------------*/
static void ds18_tim_cb(TIM_HandleTypeDef * htim)
{
    ow_callback(&g_ds18b20.one_wire);
}
/* --- Definición de funciones externas --------------------------------------*/

void api_ds18b20_inicializar(void)
{
    ow_init_t ow_init_struct;
    ow_init_struct.tim_handle = &htim2;
    ow_init_struct.gpio = GPIOB;
    ow_init_struct.pin = GPIO_PIN_2;
    ow_init_struct.tim_cb = ds18_tim_cb;
    ow_init_struct.done_cb = NULL;

    api_ds18b20_iniciar(&g_ds18b20, &ow_init_struct);

    // Actualizar los ID de ROM para todos los dispositivos.
    api_ds18b20_actualizar_rom_id(&g_ds18b20);
    while (api_ds18b20_esta_ocupado(&g_ds18b20))
        ;

    // Configurar umbrales de alarma y resolución
    api_ds18b20_config_t ds18_conf = {
        .alarm_high = 50, .alarm_low = -50, .cnv_bit = DS18B20_CNV_BIT_12};
    api_ds18b20_escribir_config(&g_ds18b20, &ds18_conf);
    while (api_ds18b20_esta_ocupado(&g_ds18b20))
        ;
}

void api_ds18b20_actualizar_mef(void)
{
    switch (g_estado_ds18b20)
    {
    case 0:
        api_ds18b20_iniciar_conversion(&g_ds18b20);
        g_estado_ds18b20 = 1;
        break;
    case 1:
        if (api_ds18b20_esta_conversion_lista(&g_ds18b20))
        {
            api_ds18b20_solicitar_lectura(&g_ds18b20);
            g_estado_ds18b20 = 2;
        }
        break;
    case 2:
        if (!api_ds18b20_esta_ocupado(&g_ds18b20))
        {
            float temp_ds18 = api_ds18b20_leer_temp_celsius(&g_ds18b20);

            float temp_real = temp_ds18 / 100.0f;

            api_lcd_posicion_cursor(3, 0);
            api_lcd_escribir_texto((uint8_t *)"Text:");
            api_lcd_posicion_cursor(3, 5);
            api_lcd_escribir_temp_ds18(temp_ds18);
            api_lcd_enviar_dato(API_DS18B20_SIMBOLO_GRADOS);
            api_lcd_enviar_dato('C');

            api_confort_termico_prediccion(temp_real);

            g_estado_ds18b20 = 0;
        }
        break;
    }
}

void api_ds18b20_actualizar_fahrenheit_mef(void)
{
    switch (g_estado_ds18b20)
    {
    case 0:
        api_ds18b20_iniciar_conversion(&g_ds18b20);
        g_estado_ds18b20 = 1;
        break;
    case 1:
        if (api_ds18b20_esta_conversion_lista(&g_ds18b20))
        {
            api_ds18b20_solicitar_lectura(&g_ds18b20);
            g_estado_ds18b20 = 2;
        }
        break;
    case 2:
        if (!api_ds18b20_esta_ocupado(&g_ds18b20))
        {
            float temp_ds18 = api_ds18b20_leer_temp_celsius(&g_ds18b20);
            float temp_ds18b29_f = api_ds18b20_leer_temp_fahrenheit(temp_ds18);

            float temp_real = temp_ds18 / 100.0f;

            api_lcd_posicion_cursor(3, 0);
            api_lcd_escribir_texto((uint8_t *)"Text:");
            api_lcd_posicion_cursor(3, 5);
            api_lcd_escribir_temp_ds18(temp_ds18b29_f);
            api_lcd_enviar_dato(API_DS18B20_SIMBOLO_GRADOS);
            api_lcd_enviar_dato('F');

            api_confort_termico_prediccion_fahrenheit(temp_real);

            g_estado_ds18b20 = 0;
        }
        break;
    }
}

void api_ds18b20_iniciar(api_ds18b20_t * p_ds18b20, ow_init_t * p_init)
{
    assert_param(p_ds18b20 != NULL);
    assert_param(p_init != NULL);

    // Establecer valor predeterminado después del encendido.
    p_ds18b20->tiempo_cnv = DS18B20_CNV_TIM_12;

    ow_init(&p_ds18b20->one_wire, p_init);
}

__INLINE bool api_ds18b20_esta_ocupado(api_ds18b20_t * p_ds18b20)
{
    assert_param(p_ds18b20 != NULL);
    return ow_is_busy(&p_ds18b20->one_wire);
}

__INLINE ow_err_t api_ds18b20_leer_ultimo_error(api_ds18b20_t * p_ds18b20)
{
    assert_param(p_ds18b20 != NULL);
    return ow_last_error(&p_ds18b20->one_wire);
}

__INLINE ow_err_t api_ds18b20_actualizar_rom_id(api_ds18b20_t * p_ds18b20)
{
    assert_param(p_ds18b20 != NULL);
    return ow_update_rom_id(&p_ds18b20->one_wire);
}

ow_err_t api_ds18b20_iniciar_conversion(api_ds18b20_t * p_ds18b20)
{
    assert_param(p_ds18b20 != NULL);

    p_ds18b20->ds18b20_tiempo_inicio = api_ds18b20_port_obtener_tiempo();

    return ow_xfer(&p_ds18b20->one_wire, DS18B20_CMD_CONV, NULL, 0, 0);
}

ow_err_t api_ds18b20_escribir_config(api_ds18b20_t * p_ds18b20,
                                     api_ds18b20_config_t * p_config)
{
    uint8_t w_data[3];

    // Configuración base para 12 bits
    uint8_t conf_reg = 0x7F;

    assert_param(p_ds18b20 != NULL);
    assert_param(p_config != NULL);

    switch (p_config->cnv_bit)
    {
    case DS18B20_CNV_BIT_9:
        conf_reg = 0x1F;
        p_ds18b20->tiempo_cnv = DS18B20_CNV_TIM_9;
        break;
    case DS18B20_CNV_BIT_10:
        conf_reg = 0x3F;
        p_ds18b20->tiempo_cnv = DS18B20_CNV_TIM_10;
        break;
    case DS18B20_CNV_BIT_11:
        conf_reg = 0x5F;
        p_ds18b20->tiempo_cnv = DS18B20_CNV_TIM_11;
        break;
    default:
        conf_reg = 0x7F;
        p_ds18b20->tiempo_cnv = DS18B20_CNV_TIM_12;
        break;
    }

    // Escribir datos: TH, TL, registro de configuración
    if (p_config->alarm_high > 125)
    {
        p_config->alarm_high = 125;
    }
    if (p_config->alarm_high < -55)
    {
        p_config->alarm_high = -55;
    }
    if (p_config->alarm_low > 125)
    {
        p_config->alarm_low = 125;
    }
    if (p_config->alarm_low < -55)
    {
        p_config->alarm_low = -55;
    }
    w_data[0] = p_config->alarm_high;
    w_data[1] = p_config->alarm_low;
    w_data[2] = conf_reg;

    // Enviar comando a través de 1-Wire: Saltar ROM + Escribir en el bloc de
    // notas
    return ow_xfer(&p_ds18b20->one_wire, DS18B20_CMD_CONF, w_data, 3, 0);
}

bool api_ds18b20_esta_conversion_lista(api_ds18b20_t * p_ds18b20)
{
    assert_param(p_ds18b20 != NULL);

    return (
        (api_ds18b20_port_obtener_tiempo() - p_ds18b20->ds18b20_tiempo_inicio >=
         p_ds18b20->tiempo_cnv)
            ? true
            : false);
}

#if (OW_MAX_DEVICE == 1)

ow_err_t api_ds18b20_solicitar_lectura(api_ds18b20_t * p_ds18b20)
{
    assert_param(p_ds18b20 != NULL);

    // Enviar comando de lectura
    return ow_xfer(&p_ds18b20->one_wire, DS18B20_CMD_READ, NULL, 0, 9);
}
#else

ow_err_t api_ds18b20_solicitar_lectura(api_ds18b20_t * p_ds18b20,
                                       uint8_t rom_id)
{
    assert_param(p_ds18b20 != NULL);

    // Enviar comando de lectura
    return ow_xfer_by_id(&p_ds18b20->one_wire, rom_id, DS18B20_CMD_READ, NULL,
                         0, 9);
}
#endif

int16_t api_ds18b20_leer_temp_celsius(api_ds18b20_t * p_ds18b20)
{
    uint8_t r_data[9];
    uint16_t raw;
    int32_t temp_x100 = API_DS18B20_ERROR;
    int8_t sign = 1;
    uint8_t resolution;

    assert_param(p_ds18b20 != NULL);

    do
    {
        // Comprobar la longitud de los datos recibidos
        if (ow_read_resp(&p_ds18b20->one_wire, r_data, sizeof(r_data)) !=
            sizeof(r_data))
        {
            break;
        }

        // Comprobar CRC
        if (ow_crc(r_data, 8) != r_data[8])
        {
            break;
        }

        // Leer datos sin procesar
        raw = (uint16_t)(r_data[0] | (r_data[1] << 8));

        // Signo de verificación
        if (raw & 0x8000)
        {
            raw = (~raw + 1);
            sign = -1;
        }

        // Determinar la resolución (9–12 bits)
        resolution = ((r_data[4] & 0x60) >> 5) + 9;
        switch (resolution)
        {
        case DS18B20_CNV_BIT_9:
            // 0,5 °C por bit → 50 por bit en unidades x100
            temp_x100 = (raw >> 3) * 50;
            p_ds18b20->resolucion_ultima = DS18B20_CNV_BIT_9;
            break;
        case DS18B20_CNV_BIT_10:
            // 0,25 °C por bit → 25 por bit en unidades x100
            temp_x100 = (raw >> 2) * 25;
            p_ds18b20->resolucion_ultima = DS18B20_CNV_BIT_10;
            break;
        case DS18B20_CNV_BIT_11:
            // 0,125 °C por bit → 12,5 por bit en unidades x100 ≈ 125 / 10
            temp_x100 = (raw >> 1) * 125 / 10;
            p_ds18b20->resolucion_ultima = DS18B20_CNV_BIT_11;
            break;
        case DS18B20_CNV_BIT_12:
            // 0,0625 °C por bit → 6,25 por bit en unidades x100 = 625 / 100
            temp_x100 = raw * 625 / 100;
            p_ds18b20->resolucion_ultima = DS18B20_CNV_BIT_12;
            break;
        default:
            sign = 1;
            break;
        }

        temp_x100 *= sign;

    } while (0);

    return (int16_t)temp_x100;
}

int16_t api_ds18b20_leer_temp_fahrenheit(int16_t temp_c)
{

    if (temp_c == API_DS18B20_ERROR)
    {
        return API_DS18B20_ERROR;
    }

    // Convertir a grados Fahrenheit: F = C * 1.8 + 32
    // Multiplica todo por 100 para conservar las centésimas.
    // F_x100 = (C_x100 * 9 / 5) + 3200
    return (int16_t)((int32_t)temp_c * 9) / 5 + 3200;
}

api_ds18b20_resolucion_t api_ds18b20_ult_resolucion(api_ds18b20_t * p_ds18b20)
{
    assert_param(p_ds18b20 != NULL);

    return p_ds18b20->resolucion_ultima;
}

/* --- Cierre de documentación -----------------------------------------------*/
