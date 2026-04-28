/** @file api_reloj.c
 *  @brief Implementación del reloj del sistema.
 *
 *  @note API para el manejo del reloj de alto nivel.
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
#include "api_reloj.h"
#include "api_reloj_port.h"
#include "api_lcd.h"
#include "api_debounce.h"
#include "api_encoder.h"
#include "api_bme280.h"
#include "api_ds18b20.h"
#include "api_confort_termico.h"
#include <stdbool.h>

/* --- Definición y macros ---------------------------------------------------*/
#define MIN_MENU    0
#define MAX_MENU    2
#define MIN_REGION  0
#define MAX_REGION  4
#define MIN_ESCALA  0
#define MAX_ESCALA  1
#define MIN_COOLING 0
#define MAX_COOLING 2

/* --- Declaraciones de tipos de datos internos ------------------------------*/

/**
 * @brief Idiomas soportados por la interfaz
 */
typedef enum
{
    ESP,
    ENG,
    CANT_IDIOMAS

} idioma_t;

/* --- Definición de variables internas --------------------------------------*/
#ifdef TEST
uint8_t g_estado_reloj;
#else
static uint8_t g_estado_reloj;
#endif

static bool g_idioma_actual = ESP;
static const uint8_t POSICIONES_IDIOMA[] = {1, 10};

static uint8_t g_segundo_anterior = 0;

static const uint8_t DIA[][7][4] = {
    {"Dom", "Lun", "Mar", "Mie", "Jue", "Vie", "Sab"},
    {"Sun", "Mon", "Thu", "Wed", "Tue", "Fri", "Sat"}};

static const uint8_t MES_31[] = {ENERO,  MARZO,   MAYO,     JULIO,
                                 AGOSTO, OCTUBRE, DICIEMBRE};

static uint8_t g_indice_menu = 0;

static uint8_t g_indice_cooling = 0;

static uint8_t g_indice_region = 1;
static uint8_t g_indice_escala = 0;

tipo_refrigeracion_t g_cooling_sel = AIR_CONDITIONED;
tipo_region_t g_region_sel = AMERICAS;

static uint8_t g_escala_fahrenheit = 0;

/* --- Definición de variables externas --------------------------------------*/

/* --- Declaraciones de funciones internas -----------------------------------*/

/* --- Definición de funciones internas --------------------------------------*/

/* --- Definición de funciones externas --------------------------------------*/

void api_reloj_inicializar(void)
{
    g_estado_reloj = PRESENTARHORA;
}

void api_reloj_leer(api_reloj_t * p_reloj)
{

    api_reloj_port_leer_calendario(p_reloj);
}

void api_reloj_escribir(api_reloj_t reloj_datos)
{
    api_reloj_port_escribir_calendario(reloj_datos);
}

void api_reloj_actualizar_mef(api_reloj_t * p_reloj)
{
    switch (g_estado_reloj)
    {
    case PRESENTARHORA:
        gestionar_visualizacion_reloj(p_reloj);
        break;
    case PRESENTARTEMP:
        gestionar_visualizacion_temp_rtc(p_reloj);
        break;
    case CONFIGURAR_DIA_ESP:
        configurar_dia_espanol(p_reloj);
        break;
    case CONFIGURAR_DIA_ENG:
        configurar_dia_ingles(p_reloj);
        break;
    case CONFIGURAR_MES_ESP:
        configurar_mes_espanol(p_reloj);
        break;
    case CONFIGURAR_MES_ENG:
        configurar_mes_ingles(p_reloj);
        break;
    case CONFIGURAR_ANIO:
        configurar_anio(p_reloj);
        break;
    case CONFIGURAR_HORA:
        configurar_hora(p_reloj);
        break;
    case CONFIGURAR_MIN:
        configurar_minutos(p_reloj);
        break;
    case CONFIGURAR_SEG:
        configurar_segundos(p_reloj);
        break;
    case CONFIGURAR_IDIOMA_INI:
        mostrar_menu_idioma();
        break;
    case CONFIGURAR_IDIOMA:
        procesar_seleccion_idioma();
        break;
    case CONFIGURAR_MENU_INI:
        mostrar_menu_principal();
        break;
    case CONFIGURAR_SELECCION_MENU:
        procesar_seleccion_menu();
        break;
    case MENU_COOLING_INI:
        mostrar_menu_cooling();
        break;
    case SEL_COOLING:
        procesar_seleccion_cooling();
        break;
    case MENU_REGION_INI:
        mostrar_menu_region();
        break;
    case SEL_REGION:
        procesar_seleccion_region();
        break;
    case MENU_ESCALA_INI:
        mostrar_menu_escala();
        break;
    case SEL_ESCALA:
        procesar_seleccion_escala();
        break;
    }
}

void presentar_temp_rtc_lcd(uint8_t posicion)
{

    api_reloj_port_temp_t temp = api_reloj_port_leer_temperatura();
    api_lcd_fijar_linea_superior(API_RELOJ_POS_TEXTO_TEMP);
    if (g_idioma_actual == ESP)
    {
        api_lcd_escribir_texto((uint8_t *)"Temperatura:");
    }
    else
    {
        api_lcd_escribir_texto((uint8_t *)"Temperature:");
    }
    api_lcd_fijar_linea_inferior(API_RELOJ_POS_TEMP_RELOJ);
    api_lcd_enviar_ascii(temp.temp_ent / 10);
    api_lcd_enviar_ascii(temp.temp_ent % 10);
    api_lcd_enviar_dato('.');
    temp.temp_dec = ((temp.temp_dec & API_RELOJ_BIT_7) >> 7) * 50 +
                    ((temp.temp_dec & API_RELOJ_BIT_6) >> 6) * 25;
    api_lcd_enviar_ascii(temp.temp_dec / 10);
    api_lcd_enviar_ascii(temp.temp_dec % 10);
    api_lcd_enviar_dato(API_RELOJ_SIMBOLO_GRADOS);
    api_lcd_enviar_dato('C');
}

void presentar_fecha_lcd(api_reloj_t * p_reloj, uint8_t posicion,
                         api_reloj_lcd_lineas_t linea)
{

    if (linea == LINEA_1)
    {
        api_lcd_fijar_linea_superior(posicion);
    }
    else
    {
        api_lcd_fijar_linea_inferior(posicion);
    }
    calcular_dia_semana(p_reloj);
    api_lcd_escribir_texto(
        (uint8_t *)DIA[g_idioma_actual][(p_reloj->diasem) - 1]);
    api_lcd_enviar_dato(' ');
    if (g_idioma_actual == ENG)
    {
        api_lcd_enviar_bcd(p_reloj->mes);
        api_lcd_enviar_dato('/');
        api_lcd_enviar_bcd(p_reloj->dia);
    }
    else
    {
        api_lcd_enviar_bcd(p_reloj->dia);
        api_lcd_enviar_dato('/');
        api_lcd_enviar_bcd(p_reloj->mes);
    }
    api_lcd_enviar_dato('/');
    api_lcd_enviar_bcd(p_reloj->anio);
}

void presentar_hora_lcd(api_reloj_t * p_reloj, uint8_t posicion, uint8_t linea)
{

    if (linea == 1)
    {
        api_lcd_fijar_linea_superior(posicion);
    }
    else
    {
        api_lcd_fijar_linea_inferior(posicion);
    }
    api_lcd_enviar_bcd(p_reloj->hora);
    api_lcd_enviar_dato(':');
    api_lcd_enviar_bcd(p_reloj->min);
    api_lcd_enviar_dato(':');
    api_lcd_enviar_bcd(p_reloj->seg);
}

void gestionar_visualizacion_temp_rtc(api_reloj_t * p_reloj)
{
    uint8_t SW;
    api_reloj_leer(p_reloj);
    presentar_temp_rtc_lcd(API_RELOJ_POS_TEMP_RELOJ);
    SW = api_debounce_leer_boton();
    if (SW == PRESIONADO)
    {
        presentar_fecha_lcd(p_reloj, API_RELOJ_POS_FECHA_INI, LINEA_1);
        presentar_hora_lcd(p_reloj, API_RELOJ_POS_HORA_INI, LINEA_2);
        api_lcd_activar_cursor();
        if (g_idioma_actual == ESP)
        {
            g_estado_reloj = CONFIGURAR_DIA_ESP;
        }
        else
        {
            g_estado_reloj = CONFIGURAR_MES_ENG;
        }
    }
    else if (SW == PRES_LARGO_TIEMPO)
    {

        g_estado_reloj = CONFIGURAR_IDIOMA_INI;
    }
    if (((p_reloj->seg) & 0x0f) == 9)
    {
        api_lcd_limpiar();
        g_estado_reloj = PRESENTARHORA;
    }
}

void gestionar_visualizacion_reloj(api_reloj_t * p_reloj)
{
    uint8_t SW;
    api_reloj_leer(p_reloj);
    presentar_fecha_lcd(p_reloj, API_RELOJ_POS_FECHA_INI, LINEA_1);
    presentar_hora_lcd(p_reloj, API_RELOJ_POS_HORA_INI, LINEA_2);

    SW = api_debounce_leer_boton();
    if (SW == PRESIONADO)
    {
        presentar_fecha_lcd(p_reloj, API_RELOJ_POS_FECHA_INI, LINEA_1);
        presentar_hora_lcd(p_reloj, API_RELOJ_POS_HORA_INI, LINEA_2);
        api_lcd_activar_cursor();
        if (g_idioma_actual == ESP)
        {
            g_estado_reloj = CONFIGURAR_DIA_ESP;
        }
        else
        {
            g_estado_reloj = CONFIGURAR_MES_ENG;
        }
    }
    else if (SW == PRES_LARGO_TIEMPO)
    {

        g_estado_reloj = CONFIGURAR_MENU_INI;
    }

    if (p_reloj->seg != g_segundo_anterior)
    {
        g_segundo_anterior = p_reloj->seg;

        if ((p_reloj->seg & 0x0F) == 1)
        {
            api_bme280_actualizar_datos();
            if (g_escala_fahrenheit == 1)
            {
                api_bme280_presentar_temp_fahrenheit();
            }
            else
            {
                api_bme280_presentar_temp_hum();
            }
        }
    }

    if (g_escala_fahrenheit == 1)
    {
        api_ds18b20_actualizar_fahrenheit_mef();
    }
    else
    {
        api_ds18b20_actualizar_mef();
    }
}

void configurar_dia_espanol(api_reloj_t * p_reloj)
{
    uint8_t encoder = 0;

    api_lcd_fijar_linea_superior(API_RELOJ_POS_FECHA);
    if (api_debounce_leer_boton() == PRESIONADO)
    {
        if (p_reloj->dia == 0x30 && p_reloj->mes == FEBRERO)
        {
            p_reloj->mes = MARZO;
        }
        if (p_reloj->dia == 0x31 &&
            (p_reloj->mes == FEBRERO || p_reloj->mes == ABRIL ||
             p_reloj->mes == JUNIO || p_reloj->mes == SEPTIEMBRE ||
             p_reloj->mes == NOVIEMBRE))
        {
            (p_reloj->mes)++;
        }
        presentar_fecha_lcd(p_reloj, API_RELOJ_POS_FECHA_INI, LINEA_1);
        g_estado_reloj = CONFIGURAR_MES_ESP;
    }
    encoder = api_encoder_leer();
    if (encoder == IZQ)
    {
        decrementar_valor(&(p_reloj->dia), API_RELOJ_DIA_MIN,
                          API_RELOJ_DIA_MAX);
        presentar_fecha_lcd(p_reloj, API_RELOJ_POS_FECHA_INI, LINEA_1);
    }
    if (encoder == DER)
    {
        incrementar_valor(&(p_reloj->dia), API_RELOJ_DIA_MIN,
                          API_RELOJ_DIA_MAX);
        presentar_fecha_lcd(p_reloj, API_RELOJ_POS_FECHA_INI, LINEA_1);
    }
}

void configurar_mes_espanol(api_reloj_t * p_reloj)
{
    uint8_t encoder = 0;

    api_lcd_fijar_linea_superior(API_RELOJ_POS_MES);
    if (api_debounce_leer_boton() == PRESIONADO)
    {
        if (p_reloj->mes == FEBRERO && p_reloj->dia == 0x29)
        {
            do
            {
                incrementar_valor(&(p_reloj->anio), API_RELOJ_ANIO_MIN,
                                  API_RELOJ_ANIO_MAX);
            } while ((p_reloj->anio) % 4);
        }
        presentar_fecha_lcd(p_reloj, API_RELOJ_POS_FECHA_INI, LINEA_1);

        g_estado_reloj = CONFIGURAR_ANIO;
    }
    encoder = api_encoder_leer();
    /*
     * Como el limite del mes depende del dia ingresado al decrementar
     * o incrementar tengo que tener en cuenta lo ingresado en el dia.
     * Si el dia fue 31 solo tengo unos meses
     * si el dia tenia 30 solo queda exceptuado febrero
     * en cualquier otro caso puedo ingresar cualquier mes
     * */
    if (encoder == IZQ)
    {
        if ((p_reloj->dia) < 0x31)
        {
            // si el mes no tiene 31, lo dejo decrementar libremente
            decrementar_valor(&(p_reloj->mes), API_RELOJ_MES_MIN,
                              API_RELOJ_MES_MAX);
            if ((p_reloj->dia) == 0x30)
            {
                if (p_reloj->mes == 0x02)
                {
                    p_reloj->mes--;
                }
            }
        }
        else
        {
            // busco el limite
            uint8_t indice = buscar_indice_valor((uint8_t *)MES_31,
                                                 p_reloj->mes, sizeof(MES_31));
            if (indice == 0)
            {
                p_reloj->mes = MES_31[sizeof(MES_31) - 1];
            }
            else
            {
                p_reloj->mes = MES_31[indice - 1];
            }
        }
        presentar_fecha_lcd(p_reloj, API_RELOJ_POS_FECHA_INI, LINEA_1);
    }
    if (encoder == DER)
    {
        if ((p_reloj->dia) < 0x31)
        {
            // si el mes no tiene 31, lo dejo incrementar libremente
            incrementar_valor(&(p_reloj->mes), API_RELOJ_MES_MIN,
                              API_RELOJ_MES_MAX);
            if ((p_reloj->dia) == 0x30)
            {
                if (p_reloj->mes == 0x02)
                {
                    p_reloj->mes++;
                }
            }
        }
        else
        {
            // busco el limite
            uint8_t indice = buscar_indice_valor((uint8_t *)MES_31,
                                                 p_reloj->mes, sizeof(MES_31));
            if (indice == sizeof(MES_31) - 1)
            {
                p_reloj->mes = MES_31[0];
            }
            else
            {
                p_reloj->mes = MES_31[indice + 1];
            }
        }
        presentar_fecha_lcd(p_reloj, API_RELOJ_POS_FECHA_INI, LINEA_1);
    }
}

void configurar_dia_ingles(api_reloj_t * p_reloj)
{
    uint8_t encoder = 0;

    api_lcd_fijar_linea_superior(API_RELOJ_POS_FECHA_ING);
    if (api_debounce_leer_boton() == PRESIONADO)
    {
        presentar_fecha_lcd(p_reloj, API_RELOJ_POS_FECHA_INI, LINEA_1);
        g_estado_reloj = CONFIGURAR_ANIO;
    }
    encoder = api_encoder_leer();
    if (encoder == IZQ)
    {

        if (p_reloj->mes == ENERO || p_reloj->mes == MARZO ||
            p_reloj->mes == MAYO || p_reloj->mes == JULIO ||
            p_reloj->mes == AGOSTO || p_reloj->mes == OCTUBRE ||
            p_reloj->mes == DICIEMBRE)
        {
            decrementar_valor(&(p_reloj->dia), API_RELOJ_DIA_MIN,
                              API_RELOJ_DIA_MAX);
        }
        else if (p_reloj->mes == FEBRERO)
        {
            decrementar_valor(&(p_reloj->dia), API_RELOJ_DIA_MIN,
                              API_RELOJ_DIA_MAX - 2);
        }
        else
        {
            decrementar_valor(&(p_reloj->dia), API_RELOJ_DIA_MIN,
                              API_RELOJ_DIA_MAX - 1);
        }
        presentar_fecha_lcd(p_reloj, API_RELOJ_POS_FECHA_INI, LINEA_1);
    }
    if (encoder == DER)
    {

        if (p_reloj->mes == ENERO || p_reloj->mes == MARZO ||
            p_reloj->mes == MAYO || p_reloj->mes == JULIO ||
            p_reloj->mes == AGOSTO || p_reloj->mes == OCTUBRE ||
            p_reloj->mes == DICIEMBRE)
        {
            incrementar_valor(&(p_reloj->dia), API_RELOJ_DIA_MIN,
                              API_RELOJ_DIA_MAX);
        }
        else if (p_reloj->mes == FEBRERO)
        {
            incrementar_valor(&(p_reloj->dia), API_RELOJ_DIA_MIN,
                              API_RELOJ_DIA_MAX - 2);
        }
        else
        {
            incrementar_valor(&(p_reloj->dia), API_RELOJ_DIA_MIN,
                              API_RELOJ_DIA_MAX - 1);
        }
        presentar_fecha_lcd(p_reloj, API_RELOJ_POS_FECHA_INI, LINEA_1);
    }
}

void configurar_mes_ingles(api_reloj_t * p_reloj)
{
    uint8_t encoder = 0;

    api_lcd_fijar_linea_superior(API_RELOJ_POS_MES_ING);
    if (api_debounce_leer_boton() == PRESIONADO)
    {
        if ((p_reloj->mes == FEBRERO || p_reloj->mes == ABRIL ||
             p_reloj->mes == JUNIO || p_reloj->mes == SEPTIEMBRE ||
             p_reloj->mes == NOVIEMBRE) &&
            p_reloj->dia == 0x31)
        {
            (p_reloj->dia)--;
        }
        if (p_reloj->mes == FEBRERO && p_reloj->dia == 0x30)
        {
            (p_reloj->dia)--;
        }
        presentar_fecha_lcd(p_reloj, API_RELOJ_POS_FECHA_INI, LINEA_1);
        g_estado_reloj = CONFIGURAR_DIA_ENG;
    }
    encoder = api_encoder_leer();
    if (encoder == IZQ)
    {
        decrementar_valor(&(p_reloj->mes), API_RELOJ_MES_MIN,
                          API_RELOJ_MES_MAX);

        presentar_fecha_lcd(p_reloj, API_RELOJ_POS_FECHA_INI, LINEA_1);
    }
    if (encoder == DER)
    {
        incrementar_valor(&(p_reloj->mes), API_RELOJ_MES_MIN,
                          API_RELOJ_MES_MAX);
        presentar_fecha_lcd(p_reloj, API_RELOJ_POS_FECHA_INI, LINEA_1);
    }
}

void configurar_anio(api_reloj_t * p_reloj)
{
    uint8_t encoder = 0;

    api_lcd_fijar_linea_superior(API_RELOJ_POS_ANIO);
    if (api_debounce_leer_boton() == PRESIONADO)
    {
        g_estado_reloj = CONFIGURAR_HORA;
    }
    encoder = api_encoder_leer();
    if (encoder == IZQ)
    {
        if (p_reloj->mes == FEBRERO && p_reloj->dia == 0x29)
        {
            do
            {
                decrementar_valor(&(p_reloj->anio), API_RELOJ_ANIO_MIN,
                                  API_RELOJ_ANIO_MAX);
            } while ((p_reloj->anio) % 4);
        }
        else
        {
            decrementar_valor(&(p_reloj->anio), API_RELOJ_ANIO_MIN,
                              API_RELOJ_ANIO_MAX);
        }

        presentar_fecha_lcd(p_reloj, API_RELOJ_POS_FECHA_INI, LINEA_1);
    }
    if (encoder == DER)
    {
        if (p_reloj->mes == FEBRERO && p_reloj->dia == 0x29)
        {
            do
            {
                incrementar_valor(&(p_reloj->anio), API_RELOJ_ANIO_MIN,
                                  API_RELOJ_ANIO_MAX);
            } while ((p_reloj->anio) % 4);
        }
        else
        {
            incrementar_valor(&(p_reloj->anio), API_RELOJ_ANIO_MIN,
                              API_RELOJ_ANIO_MAX);
        }
        presentar_fecha_lcd(p_reloj, API_RELOJ_POS_FECHA_INI, LINEA_1);
    }
}

void configurar_hora(api_reloj_t * p_reloj)
{
    uint8_t encoder = 0;

    api_lcd_fijar_linea_inferior(API_RELOJ_POS_HORA);
    if (api_debounce_leer_boton() == PRESIONADO)
    {
        g_estado_reloj = CONFIGURAR_MIN;
    }
    encoder = api_encoder_leer();
    if (encoder == IZQ)
    {
        decrementar_valor(&(p_reloj->hora), API_RELOJ_HORA_MIN,
                          API_RELOJ_HORA_MAX);
        presentar_hora_lcd(p_reloj, API_RELOJ_POS_HORA_INI, LINEA_2);
    }
    if (encoder == DER)
    {
        incrementar_valor(&(p_reloj->hora), API_RELOJ_HORA_MIN,
                          API_RELOJ_HORA_MAX);
        presentar_hora_lcd(p_reloj, API_RELOJ_POS_HORA_INI, LINEA_2);
    }
}

void configurar_minutos(api_reloj_t * p_reloj)
{
    uint8_t encoder = 0;

    api_lcd_fijar_linea_inferior(API_RELOJ_POS_MINUTO);
    if (api_debounce_leer_boton() == PRESIONADO)
    {
        g_estado_reloj = CONFIGURAR_SEG;
    }
    encoder = api_encoder_leer();
    if (encoder == IZQ)
    {
        decrementar_valor(&(p_reloj->min), API_RELOJ_MINUTOS_MIN,
                          API_RELOJ_MINUTOS_MAX);
        presentar_hora_lcd(p_reloj, API_RELOJ_POS_HORA_INI, LINEA_2);
    }
    if (encoder == DER)
    {
        incrementar_valor(&(p_reloj->min), API_RELOJ_MINUTOS_MIN,
                          API_RELOJ_MINUTOS_MAX);
        presentar_hora_lcd(p_reloj, API_RELOJ_POS_HORA_INI, LINEA_2);
    }
}

void configurar_segundos(api_reloj_t * p_reloj)
{
    uint8_t encoder = 0;

    api_lcd_fijar_linea_inferior(API_RELOJ_POS_SEGUNDO);
    if (api_debounce_leer_boton() == PRESIONADO)
    {
        api_lcd_desactivar_cursor();
        api_reloj_escribir(*p_reloj);
        g_estado_reloj = PRESENTARHORA;
    }
    encoder = api_encoder_leer();
    if (encoder == IZQ)
    {
        decrementar_valor(&(p_reloj->seg), API_RELOJ_SEGUNDOS_MIN,
                          API_RELOJ_SEGUNDOS_MAX);
        presentar_hora_lcd(p_reloj, API_RELOJ_POS_HORA_INI, LINEA_2);
    }
    if (encoder == DER)
    {
        incrementar_valor(&(p_reloj->seg), API_RELOJ_SEGUNDOS_MIN,
                          API_RELOJ_SEGUNDOS_MAX);
        presentar_hora_lcd(p_reloj, API_RELOJ_POS_HORA_INI, LINEA_2);
    }
}

void mostrar_menu_idioma(void)
{
    api_lcd_limpiar();
    api_lcd_fijar_linea_superior(API_RELOJ_POS_IDIOMA);
    api_lcd_escribir_texto((uint8_t *)"IDIOMA");
    api_lcd_fijar_linea_inferior(0);
    api_lcd_escribir_texto((uint8_t *)"  ESP      ENG  ");
    api_lcd_fijar_linea_inferior(POSICIONES_IDIOMA[g_idioma_actual]);
    api_lcd_enviar_dato('>');
    g_estado_reloj = CONFIGURAR_IDIOMA;
}

void procesar_seleccion_idioma(void)
{

    if (api_debounce_leer_boton() == PRESIONADO)
    {
        api_lcd_desactivar_cursor();
        api_lcd_limpiar();
        g_estado_reloj = PRESENTARHORA;
    }
    uint8_t encoder = api_encoder_leer();
    if (encoder == IZQ)
    {
        decrementar_valor((uint8_t *)&g_idioma_actual, 0, CANT_IDIOMAS - 1);

        for (int i = 0; i < sizeof(POSICIONES_IDIOMA); i++)
        {
            api_lcd_fijar_linea_inferior(POSICIONES_IDIOMA[i]);
            if (i == g_idioma_actual)
            {
                api_lcd_enviar_dato('>');
            }
            else
            {
                api_lcd_enviar_dato(' ');
            }
        }
    }
    if (encoder == DER)
    {
        incrementar_valor((uint8_t *)&g_idioma_actual, 0, CANT_IDIOMAS - 1);
        for (int i = 0; i < sizeof(POSICIONES_IDIOMA); i++)
        {
            api_lcd_fijar_linea_inferior(POSICIONES_IDIOMA[i]);
            if (i == g_idioma_actual)
            {
                api_lcd_enviar_dato('>');
            }
            else
            {
                api_lcd_enviar_dato(' ');
            }
        }
    }
}

void decrementar_valor(uint8_t * p_valor, uint8_t limite_inf,
                       uint8_t limite_sup)
{

    uint8_t aux;
    aux = (*p_valor & 0x0f) + (((*p_valor & 0xf0) >> 4) * 10);
    if (aux == limite_inf)
    {
        aux = limite_sup;
    }
    else
    {
        aux--;
    }
    *p_valor = ((aux / 10) << 4) | (aux % 10);
}

void incrementar_valor(uint8_t * p_valor, uint8_t limite_inf,
                       uint8_t limite_sup)
{
    uint8_t aux;
    aux = (*p_valor & 0x0f) + (((*p_valor & 0xf0) >> 4) * 10);
    aux++;
    if (aux > limite_sup)
    {
        aux = limite_inf;
    }
    *p_valor = ((aux / 10) << 4) | (aux % 10);
}

uint8_t buscar_indice_valor(uint8_t * p_arreglo, uint8_t valor_buscado,
                            uint8_t limite)
{

    for (int i = 0; i < limite; i++)
    {
        if (p_arreglo[i] == valor_buscado)
        {
            return i;
        }
    }
    return API_RELOJ_ERROR;
}

void calcular_dia_semana(api_reloj_t * p_reloj)
{
    int dia, n, anio, mes;
    dia = convertir_bcd_a_dec(p_reloj->dia);
    mes = convertir_bcd_a_dec(p_reloj->mes);
    // supone que todos los calendarios que se utilizaran son a partir del 2000
    anio = convertir_bcd_a_dec(p_reloj->anio) + 2000;
    n = ((14 - mes) / 12);
    anio = (anio - n);
    mes = (mes + (12 * n) - 2);
    p_reloj->diasem = (((dia + anio + (anio / 4) - (anio / 100) + (anio / 400) +
                         ((31 * mes) / 12)) %
                        7) +
                       1);
}

uint8_t convertir_bcd_a_dec(uint8_t dato_bcd)
{
    return ((((dato_bcd & 0xf0) >> 4) * 10) + (dato_bcd & 0x0f));
}

void mostrar_menu_principal(void)
{
    api_lcd_limpiar();
    api_lcd_posicion_cursor(0, 0);
    api_lcd_escribir_texto((uint8_t *)"MENU OPCIONES:");
    api_lcd_posicion_cursor(1, 1);
    api_lcd_escribir_texto((uint8_t *)"Tipo refrigeracion");
    api_lcd_posicion_cursor(2, 1);
    api_lcd_escribir_texto((uint8_t *)"Region");
    api_lcd_posicion_cursor(3, 1);
    api_lcd_escribir_texto((uint8_t *)"Escala temperatura");

    g_indice_menu = 0;
    actualizar_cursor_menu_principal();
    g_estado_reloj = CONFIGURAR_SELECCION_MENU;
}

void actualizar_cursor_menu_principal(void)
{
    // Convertimos de BCD a decimal para usarlo en el bucle si fuera necesario
    uint8_t indice_dec =
        (g_indice_menu & 0x0f) + (((g_indice_menu & 0xf0) >> 4) * 10);

    for (int i = 0; i <= 2; i++)
    {
        // Posicionamos en la fila (i+1) porque la fila 0 es el título "Menu:"
        api_lcd_posicion_cursor(i + 1, 0);

        if (i == indice_dec)
            api_lcd_enviar_dato('>');
        else
            api_lcd_enviar_dato(' ');
    }
}

void procesar_seleccion_menu(void)
{

    if (api_debounce_leer_boton() == PRESIONADO)
    {
        api_lcd_limpiar();

        if (g_indice_menu == 0)
        {
            g_estado_reloj = MENU_COOLING_INI;
        }
        else if (g_indice_menu == 1)
        {
            g_estado_reloj = MENU_REGION_INI;
        }
        else
        {
            g_estado_reloj = MENU_ESCALA_INI;
        }
        return;
    }

    uint8_t encoder = api_encoder_leer();

    if (encoder == IZQ)
    {
        decrementar_valor(&g_indice_menu, MIN_MENU, MAX_MENU);
        actualizar_cursor_menu_principal();
    }

    if (encoder == DER)
    {
        incrementar_valor(&g_indice_menu, MIN_MENU, MAX_MENU);
        actualizar_cursor_menu_principal();
    }
}

void mostrar_menu_cooling(void)
{
    api_lcd_limpiar();
    api_lcd_posicion_cursor(0, 0);
    api_lcd_escribir_texto((uint8_t *)"TIPO REFRIGERACION:");
    api_lcd_posicion_cursor(1, 1);
    api_lcd_escribir_texto((uint8_t *)"Aire acondicionado");
    api_lcd_posicion_cursor(2, 1);
    api_lcd_escribir_texto((uint8_t *)"Modo mixto");
    api_lcd_posicion_cursor(3, 1);
    api_lcd_escribir_texto((uint8_t *)"Ventilacion natural");

    actualizar_cursor_cooling();
    g_estado_reloj = SEL_COOLING;
}

void actualizar_cursor_cooling(void)
{

    uint8_t idx =
        (g_indice_cooling & 0x0f) + (((g_indice_cooling & 0xf0) >> 4) * 10);

    for (int i = 0; i <= 2; i++)
    {
        api_lcd_posicion_cursor(i + 1, 0);
        if (i == idx)
        {
            api_lcd_enviar_dato('>');
        }
        else
        {
            api_lcd_enviar_dato(' ');
        }
    }
}

void procesar_seleccion_cooling(void)
{

    if (api_debounce_leer_boton() == PRESIONADO)
    {
        uint8_t idx_final =
            (g_indice_cooling & 0x0f) + (((g_indice_cooling & 0xf0) >> 4) * 10);
        g_cooling_sel = (tipo_refrigeracion_t)idx_final;

        api_confort_termico_poner_valor_cooling(g_cooling_sel);
        api_lcd_limpiar();
        g_estado_reloj = PRESENTARHORA;
        return;
    }

    uint8_t encoder = api_encoder_leer();

    if (encoder == IZQ)
    {
        decrementar_valor(&g_indice_cooling, MIN_COOLING, MAX_COOLING);
        actualizar_cursor_cooling();
    }

    if (encoder == DER)
    {
        incrementar_valor(&g_indice_cooling, MIN_COOLING, MAX_COOLING);
        actualizar_cursor_cooling();
    }
}

void mostrar_menu_region(void)
{
    api_lcd_limpiar();
    api_lcd_posicion_cursor(0, 0);
    api_lcd_escribir_texto((uint8_t *)"REGION:");

    api_lcd_posicion_cursor(1, 1);
    api_lcd_escribir_texto((uint8_t *)"Africa");
    api_lcd_posicion_cursor(1, 10);
    api_lcd_escribir_texto((uint8_t *)"America");
    api_lcd_posicion_cursor(2, 1);
    api_lcd_escribir_texto((uint8_t *)"Asia");
    api_lcd_posicion_cursor(2, 10);
    api_lcd_escribir_texto((uint8_t *)"Europa");
    api_lcd_posicion_cursor(3, 1);
    api_lcd_escribir_texto((uint8_t *)"Oceania");

    actualizar_cursor_region();
    g_estado_reloj = SEL_REGION;
}

void actualizar_cursor_region(void)
{

    for (int f = 1; f <= 3; f++)
    {
        api_lcd_posicion_cursor(f, 0);
        api_lcd_enviar_dato(' ');
        api_lcd_posicion_cursor(f, 9);
        api_lcd_enviar_dato(' ');
    }

    uint8_t idx =
        (g_indice_region & 0x0f) + (((g_indice_region & 0xf0) >> 4) * 10);

    // Dibujar el '>' en la coordenada correcta
    if (idx == 0)
    {
        api_lcd_posicion_cursor(1, 0);
    }
    else if (idx == 1)
    {
        api_lcd_posicion_cursor(1, 9);
    }
    else if (idx == 2)
    {
        api_lcd_posicion_cursor(2, 0);
    }
    else if (idx == 3)
    {
        api_lcd_posicion_cursor(2, 9);
    }
    else if (idx == 4)
    {
        api_lcd_posicion_cursor(3, 0);
    }

    api_lcd_enviar_dato('>');
}

void procesar_seleccion_region(void)
{
    if (api_debounce_leer_boton() == PRESIONADO)
    {

        uint8_t idx_final =
            (g_indice_region & 0x0f) + (((g_indice_region & 0xf0) >> 4) * 10);
        g_region_sel = (tipo_region_t)idx_final;
        api_confort_termico_poner_valor_region(g_region_sel);
        api_lcd_limpiar();
        g_estado_reloj = PRESENTARHORA;
        return;
    }

    uint8_t encoder = api_encoder_leer();
    if (encoder == IZQ)
    {
        decrementar_valor(&g_indice_region, MIN_REGION, MAX_REGION);
        actualizar_cursor_region();
    }
    if (encoder == DER)
    {
        incrementar_valor(&g_indice_region, MIN_REGION, MAX_REGION);
        actualizar_cursor_region();
    }
}

void mostrar_menu_escala(void)
{
    api_lcd_limpiar();
    api_lcd_posicion_cursor(0, 0);
    api_lcd_escribir_texto((uint8_t *)"ESCALA:");
    api_lcd_posicion_cursor(1, 1);
    api_lcd_escribir_texto((uint8_t *)"Celsius (C)");
    api_lcd_posicion_cursor(2, 1);
    api_lcd_escribir_texto((uint8_t *)"Fahrenheit (F)");

    actualizar_cursor_escala();
    g_estado_reloj = SEL_ESCALA;
}

void actualizar_cursor_escala(void)
{
    uint8_t idx =
        (g_indice_escala & 0x0f) + (((g_indice_escala & 0xf0) >> 4) * 10);
    for (int i = 0; i < 2; i++)
    {
        api_lcd_posicion_cursor(i + 1, 0);
        api_lcd_enviar_dato((i == idx) ? '>' : ' ');
    }
}

void procesar_seleccion_escala(void)
{
    if (api_debounce_leer_boton() == PRESIONADO)
    {
        g_escala_fahrenheit = (g_indice_escala & 0x0F); // 0 o 1
        api_lcd_limpiar();
        g_estado_reloj = PRESENTARHORA;
        return;
    }

    uint8_t encoder = api_encoder_leer();
    if (encoder == IZQ)
    {
        decrementar_valor(&g_indice_escala, MIN_ESCALA, MAX_ESCALA);
        actualizar_cursor_escala();
    }
    if (encoder == DER)
    {
        incrementar_valor(&g_indice_escala, MIN_ESCALA, MAX_ESCALA);
        actualizar_cursor_escala();
    }
}

/* --- Cierre de documentación -----------------------------------------------*/
