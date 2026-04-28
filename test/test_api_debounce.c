#include "unity.h"
#include "api_debounce.h"
#include "mock_api_delay.h"
#include "mock_api_encoder_port.h"

void setUp(void)
{
    // Configuración inicial mínima para cada test
    api_delay_inicializar_Ignore();
    api_debounce_inicializar_mef();
}

void tearDown(void)
{
}

// Test ---

void test_branch_falling_a_up_si_se_suelta_antes_del_delay(void)
{
    // 1. UP -> FALLING (Detecta flanco)
    api_encoder_port_leer_pulsador_ExpectAndReturn(true);
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_debounce_actualizar_mef();

    // 2. FALLING -> UP (El delay expira pero el botón ya no está presionado:
    // RUIDO)
    api_delay_leer_ExpectAnyArgsAndReturn(true);
    // Se soltó antes de tiempo
    api_encoder_port_leer_pulsador_ExpectAndReturn(false);
    api_debounce_actualizar_mef();

    // Verificamos que no se disparó la pulsación
    TEST_ASSERT_EQUAL(SUELTO, api_debounce_leer_boton());
}

void test_branch_raising_vuelve_a_down_si_se_presiona_en_pleno_rebote(void)
{
    // Llegar a estado DOWN
    api_encoder_port_leer_pulsador_ExpectAndReturn(true); // UP -> FALLING
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_debounce_actualizar_mef();

    api_delay_leer_ExpectAnyArgsAndReturn(true); // FALLING -> DOWN
    api_encoder_port_leer_pulsador_ExpectAndReturn(true);
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_debounce_actualizar_mef();

    // 1. DOWN -> RAISING (Se suelta el botón)
    api_encoder_port_leer_pulsador_ExpectAndReturn(false);
    api_delay_leer_ExpectAnyArgsAndReturn(false); // Inicia delay de subida
    // Check delay largo (no expira)
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_debounce_actualizar_mef();

    // 2. RAISING -> DOWN (El delay expira pero el botón se volvió a presionar:
    // RUIDO/REBOTE)
    api_delay_leer_ExpectAnyArgsAndReturn(true);
    api_encoder_port_leer_pulsador_ExpectAndReturn(true); // ¡Sigue presionado!
    api_debounce_actualizar_mef();

    // Verificamos que NO se generó el evento PRESIONADO porque volvió a DOWN
    TEST_ASSERT_EQUAL(SUELTO, api_debounce_leer_boton());
}

void test_branch_raising_despues_de_presion_larga(void)
{
    // Simular que ya estamos en DOWN y el tiempo largo expiró
    // (Estado interno: g_boton = PRES_LARGO_TIEMPO)
    api_encoder_port_leer_pulsador_ExpectAndReturn(true); // UP -> FALLING
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_debounce_actualizar_mef();
    api_delay_leer_ExpectAnyArgsAndReturn(true); // FALLING -> DOWN
    api_encoder_port_leer_pulsador_ExpectAndReturn(true);
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_debounce_actualizar_mef();

    api_encoder_port_leer_pulsador_ExpectAndReturn(true); // DOWN (se mantiene)
    api_delay_leer_ExpectAnyArgsAndReturn(true);          // Expira tiempo largo
    api_debounce_actualizar_mef();

    // 1. DOWN -> RAISING (Se suelta tras el tiempo largo)
    api_encoder_port_leer_pulsador_ExpectAndReturn(false);
    api_delay_leer_ExpectAnyArgsAndReturn(false); // Inicia delay
    api_delay_leer_ExpectAnyArgsAndReturn(true);  // Sigue reportando largo
    api_debounce_actualizar_mef();

    // 2. RAISING -> UP
    api_delay_leer_ExpectAnyArgsAndReturn(true);
    api_encoder_port_leer_pulsador_ExpectAndReturn(false);
    api_debounce_actualizar_mef();

    // Verificamos que el estado del botón se "limpió"
    TEST_ASSERT_EQUAL(SUELTO, api_debounce_leer_boton());
}

void test_leer_boton_debe_consumir_presion_corta(void)
{
    // Forzamos el estado interno de la MEF a PRESIONADO
    // Simulamos el ciclo completo de una pulsación corta
    api_encoder_port_leer_pulsador_ExpectAndReturn(true); // UP -> FALLING
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_debounce_actualizar_mef();

    api_delay_leer_ExpectAnyArgsAndReturn(true); // FALLING -> DOWN
    api_encoder_port_leer_pulsador_ExpectAndReturn(true);
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_debounce_actualizar_mef();

    api_encoder_port_leer_pulsador_ExpectAndReturn(false); // DOWN -> RAISING
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_debounce_actualizar_mef();

    api_delay_leer_ExpectAnyArgsAndReturn(
        true); // RAISING -> UP (Aquí se setea PRESIONADO)
    api_encoder_port_leer_pulsador_ExpectAndReturn(false);
    api_debounce_actualizar_mef();

    // Primera lectura: Debe devolver PRESIONADO
    TEST_ASSERT_EQUAL(PRESIONADO, api_debounce_leer_boton());

    // Segunda lectura: Debe haber vuelto a SUELTO (Auto-reset)
    TEST_ASSERT_EQUAL(SUELTO, api_debounce_leer_boton());
}

void test_leer_boton_NO_debe_consumir_presion_larga(void)
{
    // Simulamos el ciclo para llegar a PRES_LARGO_TIEMPO
    api_encoder_port_leer_pulsador_ExpectAndReturn(true); // UP -> FALLING
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_debounce_actualizar_mef();

    api_delay_leer_ExpectAnyArgsAndReturn(true); // FALLING -> DOWN
    api_encoder_port_leer_pulsador_ExpectAndReturn(true);
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_debounce_actualizar_mef();

    api_encoder_port_leer_pulsador_ExpectAndReturn(true); // Sigue en DOWN
    api_delay_leer_ExpectAnyArgsAndReturn(true);          // Expira tiempo largo
    api_debounce_actualizar_mef();

    // Primera lectura: Debe devolver PRES_LARGO_TIEMPO
    TEST_ASSERT_EQUAL(PRES_LARGO_TIEMPO, api_debounce_leer_boton());

    // Segunda lectura: ¡Debe seguir siendo PRES_LARGO_TIEMPO!
    TEST_ASSERT_EQUAL(PRES_LARGO_TIEMPO, api_debounce_leer_boton());
}

void test_branch_falling_mantiene_estado_si_delay_no_expira(void)
{
    // 1. UP -> FALLING
    api_encoder_port_leer_pulsador_ExpectAndReturn(true);
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_debounce_actualizar_mef();

    // 2. FALLING -> Se queda en FALLING porque el delay es FALSE (Branch Falsa)
    // No debería llamar a leer_pulsador() dentro de este bloque si el delay no
    // expiró
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_debounce_actualizar_mef();

    // Verificamos que no hay cambios en la salida
    TEST_ASSERT_EQUAL(SUELTO, api_debounce_leer_boton());
}

void test_branch_raising_mantiene_estado_si_delay_no_expira(void)
{
    // --- Llegar a RAISING ---
    api_encoder_port_leer_pulsador_ExpectAndReturn(true); // UP -> FALLING
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_debounce_actualizar_mef();
    api_delay_leer_ExpectAnyArgsAndReturn(true); // FALLING -> DOWN
    api_encoder_port_leer_pulsador_ExpectAndReturn(true);
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_debounce_actualizar_mef();

    // DOWN -> RAISING (Se suelta el botón)
    api_encoder_port_leer_pulsador_ExpectAndReturn(false);
    api_delay_leer_ExpectAnyArgsAndReturn(false); // Inicia delay base
    api_delay_leer_ExpectAnyArgsAndReturn(false); // Check delay largo
    api_debounce_actualizar_mef();

    // Test de la rama falsa
    // RAISING -> Se queda en RAISING porque el delay es FALSE
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_debounce_actualizar_mef();

    // El botón aún no debe marcarse como PRESIONADO porque no terminó el
    // debounce de subida
    TEST_ASSERT_EQUAL(SUELTO, api_debounce_leer_boton());
}

void test_branch_up_mantiene_estado_si_no_hay_pulsacion(void)
{
    // UP -> Se queda en UP porque leer_pulsador es FALSE
    api_encoder_port_leer_pulsador_ExpectAndReturn(false);
    api_debounce_actualizar_mef();

    TEST_ASSERT_EQUAL(SUELTO, api_debounce_leer_boton());
}

void test_branch_down_mantiene_estado_si_no_hay_cambio_ni_timeout(void)
{
    // --- Llegar a DOWN ---
    api_encoder_port_leer_pulsador_ExpectAndReturn(true); // UP -> FALLING
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_debounce_actualizar_mef();
    api_delay_leer_ExpectAnyArgsAndReturn(true); // FALLING -> DOWN
    api_encoder_port_leer_pulsador_ExpectAndReturn(true);
    api_delay_leer_ExpectAnyArgsAndReturn(false);
    api_debounce_actualizar_mef();

    // --- TEST BRANCH FALSA EN DOWN ---
    // El botón sigue presionado (no entra al IF de RAISING)
    api_encoder_port_leer_pulsador_ExpectAndReturn(true);
    // El delay largo NO ha expirado (no entra al IF de PRES_LARGO)
    api_delay_leer_ExpectAnyArgsAndReturn(false);

    api_debounce_actualizar_mef();

    TEST_ASSERT_EQUAL(SUELTO, api_debounce_leer_boton());
}
