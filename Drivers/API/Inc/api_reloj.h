/** @file api_reloj.h
 *  @brief Prototipos de funciones para utilizar el reloj del sistema.
 *
 *  Proporciona las herramientas para inicializar, leer, escribir y actualizar
 *  la máquina de estados del reloj DS3231, incluyendo configuraciones de
 * pantalla del dispositivo.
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

/* --- Definir para evitar la inclusión recursiva ----------------------------*/
#ifndef API_INC_API_RELOJ_H_
#define API_INC_API_RELOJ_H_

/* --- Cabecera C++ ----------------------------------------------------------*/

#ifdef __cplusplus
extern "C"
{
#endif

/* --- Inclusiones de archivos externos --------------------------------------*/
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

/* --- Definición y macros ---------------------------------------------------*/
#define API_RELOJ_ERROR          -1
#define API_RELOJ_SIMBOLO_GRADOS 223

// Macros de posicionamiento en LCD
#define API_RELOJ_POS_IDIOMA     5
#define API_RELOJ_POS_IDIOMA_1   1
#define API_RELOJ_POS_IDIOMA_2   10
#define API_RELOJ_POS_TEXTO_TEMP 2
#define API_RELOJ_POS_TEMP_RELOJ 5
#define API_RELOJ_POS_HORA_INI   2
#define API_RELOJ_POS_FECHA_INI  0
#define API_RELOJ_POS_FECHA      (API_RELOJ_POS_FECHA_INI + 5)
#define API_RELOJ_POS_MES        (API_RELOJ_POS_FECHA + 3)
#define API_RELOJ_POS_MES_ING    API_RELOJ_POS_FECHA
#define API_RELOJ_POS_FECHA_ING  API_RELOJ_POS_MES
#define API_RELOJ_POS_ANIO       (API_RELOJ_POS_MES + 3)
#define API_RELOJ_POS_HORA       (API_RELOJ_POS_HORA_INI + 1)
#define API_RELOJ_POS_MINUTO     (API_RELOJ_POS_HORA + 3)
#define API_RELOJ_POS_SEGUNDO    (API_RELOJ_POS_MINUTO + 3)

// Límites de tiempo y fecha
#define API_RELOJ_DIA_MAX      31
#define API_RELOJ_DIA_MIN      1
#define API_RELOJ_MES_MAX      12
#define API_RELOJ_MES_MIN      1
#define API_RELOJ_ANIO_MAX     99
#define API_RELOJ_ANIO_MIN     0
#define API_RELOJ_SEGUNDOS_MAX 59
#define API_RELOJ_SEGUNDOS_MIN 0
#define API_RELOJ_MINUTOS_MAX  59
#define API_RELOJ_MINUTOS_MIN  0
#define API_RELOJ_HORA_MAX     23
#define API_RELOJ_HORA_MIN     0
#define API_RELOJ_BIT_7        (1 << 7)
#define API_RELOJ_BIT_6        (1 << 6)

    /* --- Declaraciones de tipos de datos
     * ---------------------------------------*/

    /**
     * @brief Enumeración de meses en formato BCD.
     */
    typedef enum
    {
        ENERO = 1,
        FEBRERO,
        MARZO,
        ABRIL,
        MAYO,
        JUNIO,
        JULIO,
        AGOSTO,
        SEPTIEMBRE,
        OCTUBRE = 0x10,
        NOVIEMBRE,
        DICIEMBRE

    } api_reloj_meses_bcd_t;

    /**
     * @brief Estados de la mef del reloj.
     */
    typedef enum
    {

        PRESENTARTEMP,
        PRESENTARHORA,
        CONFIGURAR_DIA_ESP,
        CONFIGURAR_DIA_ENG,
        CONFIGURAR_MES_ESP,
        CONFIGURAR_MES_ENG,
        CONFIGURAR_ANIO,
        CONFIGURAR_HORA,
        CONFIGURAR_MIN,
        CONFIGURAR_SEG,
        CONFIGURAR_IDIOMA_INI,
        CONFIGURAR_IDIOMA,
        CONFIGURAR_MENU_INI,
        CONFIGURAR_SELECCION_MENU,
        MENU_COOLING_INI,
        SEL_COOLING,
        MENU_REGION_INI,
        SEL_REGION,
        MENU_ESCALA_INI,
        SEL_ESCALA
    } api_reloj_estado_t;

    /**
     * @brief Estructura de datos del reloj.
     */
    typedef struct
    {

        uint8_t seg;
        uint8_t min;
        uint8_t hora;
        uint8_t diasem;
        uint8_t dia;
        uint8_t mes;
        uint8_t anio;

    } api_reloj_t;

    /**
     * @brief Identificadores de líneas o filas del LCD.
     */
    typedef enum
    {
        LINEA_1 = 1,
        LINEA_2,
        LINEA_3,
        LINEA_4
    } api_reloj_lcd_lineas_t;

    /* --- Declaraciones de variables externas
     * -----------------------------------*/

    /* --- Declaraciones de funciones externas
     * -----------------------------------*/

    /**
     * @brief Inicializa la máquina de estados y valores del reloj.
     */
    void api_reloj_inicializar(void);

    /**
     * @brief Lee los valores actuales del hardware del reloj.
     * @param p_reloj Puntero a la estructura donde se guardará la lectura.
     */
    void api_reloj_leer(api_reloj_t * p_reloj);

    /**
     * @brief Escribe nuevos valores en el hardware del reloj.
     * @param reloj_datos Estructura con los datos a grabar.
     */
    void api_reloj_escribir(api_reloj_t reloj_datos);

    /**
     * @brief Actualiza la lógica de la máquina de estados del reloj.
     * @param p_reloj Puntero a la estructura de gestión.
     */
    void api_reloj_actualizar_mef(api_reloj_t * p_reloj);

    /**
     * @brief Presenta la temperatura del sensor DS3231 en el LCD.
     * @param posicion Columna de inicio en la pantalla.
     */
    void presentar_temp_rtc_lcd(uint8_t posicion);

    /**
     * @brief Presenta la fecha formateada según el idioma.
     * @param p_reloj Puntero a los datos del reloj.
     * @param posicion Columna de inicio.
     * @param linea Fila del LCD.
     */
    void presentar_fecha_lcd(api_reloj_t * p_reloj, uint8_t posicion,
                             api_reloj_lcd_lineas_t linea);

    /**
     * @brief Presenta la hora formateada (hora:minuto:Segundo).
     * @param p_reloj Puntero a los datos del reloj.
     * @param posicion Columna de inicio.
     * @param linea Fila del LCD.
     */
    void presentar_hora_lcd(api_reloj_t * p_reloj, uint8_t posicion,
                            uint8_t linea);

    /**
     * @brief Gestiona la visualización de la temperatura del rtc.
     * @param p_reloj Puntero a los datos del reloj.
     */
    void gestionar_visualizacion_temp_rtc(api_reloj_t * p_reloj);

    /**
     * @brief Gestiona la visualización de hora y fecha en la mef.
     * @param p_reloj Puntero a los datos del reloj.
     */
    void gestionar_visualizacion_reloj(api_reloj_t * p_reloj);

    /**
     * @brief Realiza la configuración del día en español.
     * @param p_reloj Puntero a los datos del reloj.
     */
    void configurar_dia_espanol(api_reloj_t * p_reloj);

    /**
     * @brief Realiza la configuración del mes en español.
     * @param p_reloj Puntero a los datos del reloj.
     */
    void configurar_mes_espanol(api_reloj_t * p_reloj);

    /**
     * @brief Realiza la configuración del día en inglés.
     * @param p_reloj Puntero a los datos del reloj.
     */
    void configurar_dia_ingles(api_reloj_t * p_reloj);

    /**
     * @brief Realiza la configuración del mes en inglés.
     * @param p_reloj Puntero a los datos del reloj.
     */
    void configurar_mes_ingles(api_reloj_t * p_reloj);

    /**
     * @brief Configura el valor del año.
     * @param p_reloj Puntero a los datos del reloj.
     */
    void configurar_anio(api_reloj_t * p_reloj);

    /**
     * @brief Configura el valor de la hora.
     * @param p_reloj Puntero a los datos del reloj.
     */
    void configurar_hora(api_reloj_t * p_reloj);

    /**
     * @brief Configura el valor de los minutos.
     * @param p_reloj Puntero a los datos del reloj.
     */
    void configurar_minutos(api_reloj_t * p_reloj);

    /**
     * @brief Configura el valor de los segundos.
     * @param p_reloj Puntero a los datos del reloj.
     */
    void configurar_segundos(api_reloj_t * p_reloj);

    /**
     * @brief Muestra el menú inicial de selección de idioma.
     */
    void mostrar_menu_idioma(void);

    /**
     * @brief Procesa la selección de idioma del usuario.
     */
    void procesar_seleccion_idioma(void);

    /**
     * @brief Función que se encarga de decrementar una variable y mantenerla
     * entre los limites
     * @param p_valor Puntero a la variable a decrementar.
     * @param limite_inf Limite inferior.
     * @param limite_sup Liminte superior
     */
    void decrementar_valor(uint8_t * p_valor, uint8_t limite_inf,
                           uint8_t limite_sup);

    /**
     * @brief Función que se encarga de incrementar una variable y mantenerla
     * entre los limites
     * @param p_valor Puntero a la variable a incrementar.
     * @param limite_inf Limite inferior.
     * @param limite_sup Liminte superior
     */
    void incrementar_valor(uint8_t * p_valor, uint8_t limite_inf,
                           uint8_t limite_sup);

    /**
     * @brief Función que busca el limite de acuerdo al día ingresado.
     * @param p_arreglo Puntero al vector donde buscar.
     * @param valor_buscado Valor a buscar.
     * @param limite Limite hasta donde buscar.
     * @return uint8_t Posicion donde estaba el elemento o ERROR en caso de no
     * encontrarlo.
     */
    uint8_t buscar_indice_valor(uint8_t * p_arreglo, uint8_t valor_buscado,
                                uint8_t limite);

    /**
     * @brief Funciòn que implementa el algoritmo de Zeller para determinar el
     * dia de la semana.
     * @param p_reloj Puntero a los datos del reloj.
     */
    void calcular_dia_semana(api_reloj_t * p_reloj);

    /**
     * @brief Convierte un valor de formato BCD a Decimal.
     * @param dato_bcd  El valor en BCD a convertir.
     * @return uint8_t Valor convertido en binario puro.
     */
    uint8_t convertir_bcd_a_dec(uint8_t dato_bcd);

    /**
     * @brief Muestra el menú principal de configuracion del dispositivo SIMA.
     */
    void mostrar_menu_principal(void);

    /**
     * @brief Procesa la selección de configuracion del usuario.
     */
    void procesar_seleccion_menu(void);

    /**
     * @brief Muestra el menú de tipo de refrigeracion con las opciones a
     * elegir.
     */
    void mostrar_menu_cooling(void);

    /**
     * @brief Procesa la selección de tipo de refrigeracion que eligio el
     * usuario.
     */
    void procesar_seleccion_cooling(void);

    /**
     * @brief Muestra el menú de region con las opciones a elegir.
     */
    void mostrar_menu_region(void);

    /**
     * @brief Procesa la selección de region que eligio el usuario.
     */
    void procesar_seleccion_region(void);

    /**
     * @brief Muestra el menú de cambio de escala con las opciones a elegir.
     */
    void mostrar_menu_escala(void);

    /**
     * @brief Procesa la selección de escala de temperatura que eligio el
     * usuario.
     */
    void procesar_seleccion_escala(void);

    /**
     * @brief Funcion auxiliar que actualiza la posicion del cursor en el menu
     * principal.
     */
    void actualizar_cursor_menu_principal(void);

    /**
     * @brief Funcion auxiliar que actualiza la posicion del cursor en el menu
     * de refrigeracion.
     */
    void actualizar_cursor_cooling(void);

    /**
     * @brief Funcion auxiliar que actualiza la posicion del cursor en el menu
     * de region.
     */
    void actualizar_cursor_region(void);

    /**
     * @brief Funcion auxiliar que actualiza la posicion del cursor en el menu
     * de escala.
     */
    void actualizar_cursor_escala(void);

/* --- Cierre de documentación -----------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif /* API_INC_API_RELOJ_H_ */
