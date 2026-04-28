/** @file api_confort_termico.h
 *  @brief Prototipos de funciones para la gestión del modelo de IA.
 *
 * Proporciona funciones para inicializar y realizar la inferencia del modelo de
 * confort adaptativo
 *
 * @note API para el manejo del sensor BME280 de alto nivel.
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
#ifndef API_INC_API_CONFORT_TERMICO_H_
#define API_INC_API_CONFORT_TERMICO_H_

/* --- Cabecera C++ ----------------------------------------------------------*/

#ifdef __cplusplus
extern "C"
{
#endif

/* --- Inclusiones de archivos externos --------------------------------------*/
#include <stdint.h>

    /* --- Definición y macros
     * ---------------------------------------------------*/

#define API_CONFORT_TERMICO_SIMBOLO_GRADOS 223

    /* --- Declaraciones de tipos de datos
     * ---------------------------------------*/

    /**
     * @brief Estructura para el One-Hot encoding manual del tipo de
     * refrigeracion.
     */
    typedef enum
    {
        AIR_CONDITIONED = 0,
        MIXED_MODE,
        NATURALLY_VENTILATED
    } tipo_refrigeracion_t;

    /**
     * @brief Estructura para el One-Hot encoding manual segun la region
     */
    typedef enum
    {
        AFRICA = 0,
        AMERICAS,
        ASIA,
        EUROPE,
        OCEANIA
    } tipo_region_t;

    /* --- Declaraciones de variables externas
     * -----------------------------------*/

    /* --- Declaraciones de funciones externas
     * -----------------------------------*/

    /**
     * @brief Inicializa el modelo de ia para el confort termico adaptativo
     */
    void api_confort_termico_inicializar(void);

    /**
     * @brief Prepara los datos de entrada del modelo de ia
     * @param t_out temperatura externa del edificio u oficina
     * @param cooling tipo de refrigeracion (aire acondicionado, modo mixto,
     * ventilacion natural)
     * @param region ubicacion (Africa, America, Asia, Europa, Oceania)
     */
    void api_confort_termico_preparar_input(float t_out,
                                            tipo_refrigeracion_t cooling,
                                            tipo_region_t region);

    /**
     * @brief Ejecuta la inferencia del modelo de ia
     * @param in_data puntero a los datos de entrada del modelo de ia
     * @param out_data puntero a los datos de salida del modelo de ia
     */
    void api_confort_termico_inferencia(float * in_data, float * out_data);

    /**
     * @brief Ejecuta la secuencia para realizar la predicción del modelo
     * adaptativo
     * @param t_out temperatura externa del edificio u oficina
     */
    void api_confort_termico_prediccion(float t_out);

    /**
     * @brief Ejecuta la predicción con el valor de temperatura en fahrenheit
     * @param t_out temperatura externa del edificio u oficina
     */
    void api_confort_termico_prediccion_fahrenheit(float t_out);

    /**
     * @brief Actualiza el tipo de refrigeración que se va a utilizar
     * @param g_cooling_sel actualiza el tipo de refrigeración seleccionada por
     * el usuario
     */
    void
    api_confort_termico_poner_valor_cooling(tipo_refrigeracion_t g_cooling_sel);

    /**
     * @brief Actualiza la region que se va a utilizar
     * @param g_region_sel actualiza la region seleccionada por el usuario
     */
    void api_confort_termico_poner_valor_region(tipo_region_t g_region_sel);

/* --- Cierre de documentación -----------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif /* API_INC_API_CONFORT_TERMICO_H_ */
