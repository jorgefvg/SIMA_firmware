#include "unity.h"
#include "api_confort_termico.h"

/* Mocks */
#include "mock_network.h"
#include "mock_api_lcd.h"
#include "mock_main.h"

#ifndef AI_ERROR_NONE
#define AI_ERROR_NONE 0
#endif

#ifndef AI_HANDLE_PTR
#define AI_HANDLE_PTR(x) (x)
#endif

// Buffers fake
static ai_buffer fake_input[1];
static ai_buffer fake_output[1];

static int run_callback(ai_handle network, const ai_buffer * input,
                        ai_buffer * output, int cmock_num_calls)
{
    float * out = (float *)output[0].data;
    out[0] = 25.5f; // valor simulado del modelo
    return 1;
}

void setUp(void)
{
    ai_network_inputs_get_IgnoreAndReturn(fake_input);
    ai_network_outputs_get_IgnoreAndReturn(fake_output);
}

void tearDown(void)
{
}

void test_api_confort_termico_inicializar_ok(void)
{
    ai_error err;
    err.type = AI_ERROR_NONE;

    ai_network_create_and_init_ExpectAnyArgsAndReturn(err);

    api_confort_termico_inicializar();
}

void test_api_confort_termico_inicializar_error(void)
{
    ai_error err;
    err.type = 1;

    ai_network_create_and_init_ExpectAnyArgsAndReturn(err);

    Error_Handler_Expect();

    api_confort_termico_inicializar();
}

void test_api_confort_termico_inferencia_ok(void)
{
    float in[9] = {0};
    float out[1] = {0};

    ai_network_run_ExpectAnyArgsAndReturn(1);

    api_confort_termico_inferencia(in, out);
}

void test_api_confort_termico_inferencia_error(void)
{
    float in[9] = {0};
    float out[1] = {0};

    ai_network_run_ExpectAnyArgsAndReturn(0);

    Error_Handler_Expect();

    api_confort_termico_inferencia(in, out);
}

void test_api_confort_termico_prediccion(void)
{
    ai_network_run_StubWithCallback(run_callback);

    api_lcd_posicion_cursor_Expect(0, 14);
    api_lcd_escribir_texto_Expect((uint8_t *)"Tconf:");

    api_lcd_posicion_cursor_Expect(1, 13);
    api_lcd_escribir_flotante_Expect(25.5f);
    api_lcd_enviar_dato_Expect(API_CONFORT_TERMICO_SIMBOLO_GRADOS);
    api_lcd_enviar_dato_Expect('C');

    api_confort_termico_prediccion(30.0f);
}

void test_api_confort_termico_prediccion_fahrenheit(void)
{
    ai_network_run_StubWithCallback(run_callback);

    float expected_f = (25.5f * 9.0f / 5.0f) + 32.0f;

    api_lcd_posicion_cursor_Expect(0, 14);
    api_lcd_escribir_texto_Expect((uint8_t *)"Tconf:");

    api_lcd_posicion_cursor_Expect(1, 13);
    api_lcd_escribir_flotante_Expect(expected_f);
    api_lcd_enviar_dato_Expect(API_CONFORT_TERMICO_SIMBOLO_GRADOS);
    api_lcd_enviar_dato_Expect('F');

    api_confort_termico_prediccion_fahrenheit(30.0f);
}

void test_api_confort_termico_set_cooling(void)
{
    api_confort_termico_poner_valor_cooling(MIXED_MODE);
    TEST_PASS();
}

void test_api_confort_termico_set_region(void)
{
    api_confort_termico_poner_valor_region(EUROPE);
    TEST_PASS();
}

void test_api_confort_termico_preparar_input_cobertura_total(void)
{
    /* Cooling: probar los 3 */
    api_confort_termico_preparar_input(25.0f, AIR_CONDITIONED, AFRICA);
    api_confort_termico_preparar_input(25.0f, MIXED_MODE, AMERICAS);
    api_confort_termico_preparar_input(25.0f, NATURALLY_VENTILATED, ASIA);

    /* Región: probar las restantes */
    api_confort_termico_preparar_input(25.0f, AIR_CONDITIONED, EUROPE);
    api_confort_termico_preparar_input(25.0f, AIR_CONDITIONED, OCEANIA);

    TEST_PASS();
}
