#include "unity.h"
#include "api_encoder.h"
#include "mock_api_delay.h"
#include "mock_api_encoder_port.h"

void setUp(void)
{
    // Mokeamos la inicialización
    api_encoder_port_inicializar_Expect();
    api_delay_inicializar_Ignore();
    api_encoder_inicializar();
}

void tearDown(void)
{
}

// TEST SECUENCIA GIRO DERECHA (DER)
void test_giro_derecha_completo(void)
{
    // 1. INI -> E11 (Estado estable en reposo con pull-ups)
    api_encoder_port_leer_pines_ExpectAndReturn(3); // PINCLK(1) + PINDT(2)
    api_encoder_actualizar_mef();

    // 2. E11 -> E10Der (Baja CLK, DT sigue en 1)
    api_encoder_port_leer_pines_ExpectAndReturn(2); // PINDT
    api_encoder_actualizar_mef();

    // 3. E10Der -> E00 (Baja DT, ahora ambos en 0)
    api_encoder_port_leer_pines_ExpectAndReturn(0); // NOENC
    api_encoder_actualizar_mef();

    // Verificamos que se marcó giro DER al llegar a E00
    TEST_ASSERT_EQUAL(DER, api_encoder_leer());
    // El segundo leer debe ser NOGIRA
    TEST_ASSERT_EQUAL(NOGIRA, api_encoder_leer());
}

// EST SECUENCIA GIRO IZQUIERDA (IZQ)
void test_giro_izquierda_completo(void)
{
    // 1. INI -> E11
    api_encoder_port_leer_pines_ExpectAndReturn(3);
    api_encoder_actualizar_mef();

    // 2. E11 -> E01Izq (Baja DT, CLK sigue en 1)
    api_encoder_port_leer_pines_ExpectAndReturn(1); // PINCLK
    api_encoder_actualizar_mef();

    // 3. E01Izq -> E00 (Baja CLK, ambos en 0)
    api_encoder_port_leer_pines_ExpectAndReturn(0);
    api_encoder_actualizar_mef();

    TEST_ASSERT_EQUAL(IZQ, api_encoder_leer());
}

// TEST TRANSICIONES DESDE E00 (Giro continuando desde el centro)
void test_giro_derecha_desde_e00(void)
{
    // Forzamos llegar a E00 (via INI)
    api_encoder_port_leer_pines_ExpectAndReturn(0);
    api_encoder_actualizar_mef();

    // E00 -> E01Der (Sube CLK)
    api_encoder_port_leer_pines_ExpectAndReturn(1); // PINCLK
    api_encoder_actualizar_mef();

    // E01Der -> E11 (Sube DT)
    api_encoder_port_leer_pines_ExpectAndReturn(3);
    api_encoder_actualizar_mef();

    TEST_ASSERT_EQUAL(DER, api_encoder_leer());
}

// TEST DE RAMAS DE RETROCESO (FALLBACKS)
void test_retroceso_en_giro_izq(void)
{
    // INI -> E11
    api_encoder_port_leer_pines_ExpectAndReturn(3);
    api_encoder_actualizar_mef();

    // E11 -> E01Izq
    api_encoder_port_leer_pines_ExpectAndReturn(1);
    api_encoder_actualizar_mef();

    // Retroceso: E01Izq -> E11 (En lugar de ir a E00, vuelve a subir el pin)
    api_encoder_port_leer_pines_ExpectAndReturn(3);
    api_encoder_actualizar_mef();

    // No debe haber giro
    TEST_ASSERT_EQUAL(NOGIRA, api_encoder_leer());
}

void test_movimiento_invalido_en_ini_mantiene_estado(void)
{
    // Si en INI leemos algo que no es 11 ni 00
    api_encoder_port_leer_pines_ExpectAndReturn(1);
    api_encoder_actualizar_mef();

    // Debería seguir en INI (esto cubre la rama default del switch
    // implícitamente o el no entrar a los IF)
    TEST_ASSERT_EQUAL(NOGIRA, api_encoder_leer());
}

// TRANSICIONES DESDE E00 (Centro del giro)
void test_E00_a_E01Der_cuando_sube_CLK(void)
{
    // Forzamos llegar a E00 desde INI
    api_encoder_port_leer_pines_ExpectAndReturn(NOENC);
    api_encoder_actualizar_mef();

    // E00 -> E01Der (Sube solo CLK)
    api_encoder_port_leer_pines_ExpectAndReturn(PINCLK); // 1
    api_encoder_actualizar_mef();

    // Verificamos que estamos en E01Der (si sube DT+CLK ahora, debe dar DER)
    api_encoder_port_leer_pines_ExpectAndReturn(PINCLK + PINDT); // 3
    api_encoder_actualizar_mef();
    TEST_ASSERT_EQUAL(DER, api_encoder_leer());
}

void test_E00_a_E10Izq_cuando_sube_DT(void)
{
    // Forzamos llegar a E00
    api_encoder_port_leer_pines_ExpectAndReturn(NOENC);
    api_encoder_actualizar_mef();

    // E00 -> E10Izq (Sube solo DT)
    api_encoder_port_leer_pines_ExpectAndReturn(PINDT); // 2
    api_encoder_actualizar_mef();

    // Verificamos que estamos en E10Izq (si sube DT+CLK ahora, debe dar IZQ)
    api_encoder_port_leer_pines_ExpectAndReturn(PINCLK + PINDT); // 3
    api_encoder_actualizar_mef();
    TEST_ASSERT_EQUAL(IZQ, api_encoder_leer());
}

// TRANSICIONES DE RETROCESO (RAMAS "FALSE" O DE ERROR
void test_E10Der_vuelve_a_E11_si_hay_rebote(void)
{
    // 1. INI -> E11
    api_encoder_port_leer_pines_ExpectAndReturn(PINCLK + PINDT);
    api_encoder_actualizar_mef();
    // 2. E11 -> E10Der (Baja CLK)
    api_encoder_port_leer_pines_ExpectAndReturn(PINDT);
    api_encoder_actualizar_mef();

    // 3. E10Der -> E11 (CLK vuelve a subir, rebote/error)
    api_encoder_port_leer_pines_ExpectAndReturn(PINCLK + PINDT);
    api_encoder_actualizar_mef();

    TEST_ASSERT_EQUAL(NOGIRA, api_encoder_leer());
}

void test_E01Der_vuelve_a_E00_si_CLK_baja_de_nuevo(void)
{
    // 1. Llegar a E00
    api_encoder_port_leer_pines_ExpectAndReturn(NOENC);
    api_encoder_actualizar_mef();
    // 2. E00 -> E01Der (Sube CLK)
    api_encoder_port_leer_pines_ExpectAndReturn(PINCLK);
    api_encoder_actualizar_mef();

    // 3. E01Der -> E00 (CLK vuelve a bajar)
    api_encoder_port_leer_pines_ExpectAndReturn(NOENC);
    api_encoder_actualizar_mef();

    TEST_ASSERT_EQUAL(NOGIRA, api_encoder_leer());
}

void test_E10Izq_vuelve_a_E00_si_DT_baja_de_nuevo(void)
{
    // 1. Llegar a E00
    api_encoder_port_leer_pines_ExpectAndReturn(NOENC);
    api_encoder_actualizar_mef();
    // 2. E00 -> E10Izq (Sube DT)
    api_encoder_port_leer_pines_ExpectAndReturn(PINDT);
    api_encoder_actualizar_mef();

    // 3. E10Izq -> E00 (DT vuelve a bajar)
    api_encoder_port_leer_pines_ExpectAndReturn(NOENC);
    api_encoder_actualizar_mef();

    TEST_ASSERT_EQUAL(NOGIRA, api_encoder_leer());
}

void test_E01Izq_vuelve_a_E11_si_DT_sube_de_nuevo(void)
{
    // 1. INI -> E11
    api_encoder_port_leer_pines_ExpectAndReturn(PINCLK + PINDT);
    api_encoder_actualizar_mef();
    // 2. E11 -> E01Izq (Baja DT)
    api_encoder_port_leer_pines_ExpectAndReturn(PINCLK);
    api_encoder_actualizar_mef();

    // 3. E01Izq -> E11 (DT vuelve a subir)
    api_encoder_port_leer_pines_ExpectAndReturn(PINCLK + PINDT);
    api_encoder_actualizar_mef();

    TEST_ASSERT_EQUAL(NOGIRA, api_encoder_leer());
}
