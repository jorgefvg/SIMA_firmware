# Arquitectura y diseño detallado

Documento con la arquitectura y el diseño detallado del firmware del sistema SIMA.


| REV | YYYY.MM.DD | Autor           | Descripción de los cambios           |
|-----|------------|-----------------|--------------------------------------|
|   1 | 2025.11.14 | Jorge Vásquez   | Versión inicial del archivo          |

## Introducción

### Propósito
Este documento describe la arquitectura y el diseño detallado del firmware para el dispositivo SIMA. Define los patrones arquitectónicos utilizados, los componentes de software, sus interfaces y responsabilidades. Está dirigido a desarrolladores encargados de la implementación y al equipo de pruebas de sistema.

### Ámbito del sistema
El dispositivo **SIMA (sistema inteligente de monitoreo ambiental)** es un equipo autónomo destinado a la gestión del confort térmico en oficinas y apartamentos, utilizando sensores ambientales y modelos de Inteligencia Artificial.

### Referencias
- [Especificación de Requisitos](Documentos/requisitos.md)

## Diagrama de bloques del sistema

@startuml
' Ajuste de tamaño de fuente global
skinparam defaultFontSize 16
skinparam titleFontSize 20

skinparam packageStyle rectangle
' Colores Estilo ST
!define ST_BLUE #AliceBlue
!define ST_GREEN #HoneyDew
!define ST_GREY #GhostWhite

title Figura 3.1: Diagrama de Bloques

' --- ALIMENTACIÓN (ARRIBA) ---
package "Sistema de energía" as Power ST_GREEN {
    [Batería 18650] --> [Módulo cargador]
}

' --- BLOQUE CENTRAL (STM32) ---
node "Kit de desarrollo STM32L4\n(Microcontrolador STM32L475)" as MCU ST_BLUE {
    port " " as p_left
    port " " as p_right
    port " " as p_top
}

' --- SENSORES (IZQUIERDA) ---
package "Sensores y reloj del sistema" as Sens ST_GREY {
    [Sensor DS18B20] as Sonda
    [Sensor BME280] as BME
    [Módulo reloj DS3231] as RTC
}

' --- INTERFAZ (DERECHA) ---
package "Interfaz de usuario" as UI ST_GREY {
    [Pantalla LCD 20x4] as LCD
    [Encoder rotativo] as Encoder
}

' --- CONEXIONES ESTILO BUS ---
Power --> p_right : 5 V

' Conexiones Izquierda
Sonda <--> p_left : Onewire
BME <--> p_left : I2C
RTC <--> p_left : I2C

' Conexiones Derecha
p_top <--> LCD : I2C
p_top <--> Encoder : CLK, DT, SW
@enduml



## Arquitectura del Sistema

### Patrones Arquitectónicos
Se han implementado dos patrones principales para garantizar la mantenibilidad y escalabilidad:

1.  **Arquitectura en capas:** El software se organiza en niveles de abstracción que separan la lógica de aplicación del hardware físico. Donde cada capa se considera un componente de software.
2.  **Patrón de Portabilidad (Encapsulamiento de Hardware):** Se utiliza una estructura de archivos dual (`api_modulo.c` y `api_modulo_port.c`). El archivo `_port.c` actúa como puente hacia la HAL de STMicroelectronics, permitiendo migrar el código a otros microcontroladores cambiando solo la capa de puerto.

@startuml
skinparam componentStyle rectangle
title Arquitectura del sistema

frame "Capa de aplicación" #AliceBlue {
  [main.c] as MAIN
}

frame "Capa de drivers API (alto nivel)" #Lavender {
  [api_bme280.c] as BME_API
  [api_ds18b20.c] as DS_API
  [api_lcd.c] as LCD_API
  [api_reloj.c] as RTC_API
  [api_encoder.c] as ENC_API
  [api_confort_termico.c] as CONFORT
  [api_debounce.c] as DEBOUNCE_API
  [api_delay.c] as DELAY_API
}

frame "Capa de portabilidad (bajo nivel)" #LightYellow {
  [api_bme280_port.c] as BME_PORT
  [api_ds18b20_port.c] as DS_PORT
  [api_lcd_port.c] as LCD_PORT
  [api_reloj_port.c] as RTC_PORT
  [api_encoder_port.c] as ENC_PORT
  [api_delay_port.c] as DELAY_PORT
}

frame "Capa de IA" #HoneyDew {
  [network.c / data.c] as AI_NET
}

frame "Capa de middlewares y bibliotecas" #OldLace {
  [X-CUBE-AI] as ST_AI
  [libs_onewire.c] as ONEWIRE
}

frame "Capa de abstracción de hardware" #MistyRose {
  [HAL / CMSIS] as HAL
}

' Flujo de comunicación
MAIN --> BME_API
MAIN --> DS_API
MAIN --> LCD_API
MAIN --> RTC_API
MAIN --> ENC_API
MAIN --> CONFORT
MAIN --> DEBOUNCE_API
MAIN --> DELAY_API

' Relaciones de Drivers
BME_API <--> BME_PORT
LCD_API <--> LCD_PORT
RTC_API <--> RTC_PORT
ENC_API <--> ENC_PORT
DELAY_API <--> DELAY_PORT

' Caso especial DS18B20 con OneWire
DS_API <--> DS_PORT
DS_PORT --> ONEWIRE
ONEWIRE --> HAL

' Relaciones de IA
CONFORT <--> AI_NET
AI_NET <--> ST_AI
ST_AI --> HAL

' Conexión final a Hardware
BME_PORT --> HAL
LCD_PORT --> HAL
RTC_PORT --> HAL
ENC_PORT --> HAL
DELAY_PORT --> HAL

@enduml


### Descripción de capas

- **Capa de aplicación:**
contiene la configuración de periféricos generada por el entorno (GPIO, I2C, TIM, CRC) y el bucle principal de control. Es la encargada de orquestar el flujo de datos entre los sensores y el modelo de IA.
- **Capa de drivers API:**
Es el núcleo funcional del firmware.
  - **Archivos API:** implementan la lógica de negocio (ejemplo: convertir una lectura del sensor bme280 en grados Celsius).
- **Capa de portabilidad:**
  - **Archivos PORT:** contienen las llamadas específicas a la HAL que se comunica con el hardware. Si se cambia de microcontrolador, solo se modifican estos archivos.
- **Capa de IA:**
  - **Archivos IA:** contiene el modelo de IA convertido de Python a C. Proporciona la función de inferencia que determina la temperatura neutral basada en las entradas del sensor de temperatura ds18b20, tipo de refrigeracion y region geografica actual.
- **Capa de middlewares y bibliotecas:**
  - **Archivos middleware:** biblioteca de soporte que permite que el modelo de IA funcione sobre el hardware.
  - **Archivos LIBS:** incluye soporte para el protocolo OneWire (sensor DS18B20).
- **Capa de abstracción de hardware:**
  - **Archivos HAL/CMSIS:** proporcionada por STMicroelectronics para el acceso directo a los registros del procesador ARM Cortex-L4.

## Diseño detallado
El manejo del encoder se implementa mediante una maquina de estados finitos (MEF). El siguiente diagrama describe las entradas y salidas de cada estado del encoder.

@startuml
title MEF del encoder - api_encoder.c

[*] --> INI #AliceBlue

INI --> E11 #Lavender: 11
INI --> E00 #Lavender: DT = 0 CLK = 0

' --- Ciclo de bajada (de E11 a E00) ---
E11 -down-> E01Izq #HoneyDew: 01
E11 -down-> E10Der #HoneyDew: 10

E01Izq -down-> E00 : 00\ngiro = Izquierda
E10Der -down-> E00 : 00\ngiro = Derecha

' --- Ciclo de subida (de E00 a E11) ---
E00 -up-> E01Der #HoneyDew: 01
E00 -up-> E10Izq #HoneyDew: 10

E01Der -up-> E11 : 11\ngiro = Derecha
E10Izq -up-> E11 : 11\ngiro = Izquierda

' --- Transiciones de correccion/cancelacion ---
E01Izq --> E11 : 11
E10Der --> E11 : 11
E01Der --> E00 : 00
E10Izq --> E00 : 00

@enduml

Para el manejo del boton del encoder se implemento una maquina de estados para controlar la logica de antirebote (debounce).

@startuml
title MEF antirebote - api_debounce.c

' Forzamos flujo de arriba hacia abajo
[*] -down-> BUTTON_UP

state BUTTON_UP #AliceBlue
state BUTTON_DOWN #AliceBlue
state BUTTON_FALLING #HoneyDew
state BUTTON_RAISING #HoneyDew
state RAISING_DECISION <<choice>>

' Flujo principal hacia abajo
BUTTON_UP -down-> BUTTON_FALLING : pulsador == true\niniciar retardo_base (40ms)

BUTTON_FALLING -down-> BUTTON_DOWN : pulsador == true y\nretardo_base cumplido\niniciar retardo_largo (3s)

BUTTON_DOWN -down-> BUTTON_RAISING : pulsador == false\niniciar retardo_base (40ms)

' Decisiones a la derecha y retorno hacia arriba
BUTTON_RAISING -right-> RAISING_DECISION : pulsador == false y\nretardo_base cumplido

RAISING_DECISION -up-> BUTTON_UP : g_boton != PRES_LARGO_TIEMPO\nentonces g_boton = PRESIONADO
RAISING_DECISION -up-> BUTTON_UP : g_boton == PRES_LARGO_TIEMPO\nentonces g_boton = SUELTO

' Flujos de corrección (Rebotes)
BUTTON_FALLING -up-> BUTTON_UP : pulsador == false\nretardo_base cumplido
BUTTON_RAISING -left-> BUTTON_DOWN : pulsador == true\nretardo_base cumplido

' Auto-transición
BUTTON_DOWN -> BUTTON_DOWN : retardo_largo cumplido\ng_boton = PRES_LARGO_TIEMPO

@enduml

Para el manejo del reloj del sistema, control de menus de configuracion y visualizacion de los datos en pantalla, se implemento una maquina de estados finitos.

@startuml

' Colores pastel para los estados
skinparam state {
    BackgroundColor #FDFD96
    BorderColor #B8B800
    BackgroundColor<<Reloj>> #FFD1DC
    BorderColor<<Reloj>> #FF91A4
    BackgroundColor<<Opciones>> #C1E1C1
    BorderColor<<Opciones>> #77DD77
}

title MEF Gestión de Menús y Reloj - SIMA

[*] --> MENU_PRINCIPAL

' --- BLOQUE IZQUIERDO: CONFIGURACIÓN RELOJ (Color Rosa Pastel) ---
state "CONFIGURAR_DIA" as CONFIGURAR_DIA <<Reloj>>
state "CONFIGURAR_MES" as CONFIGURAR_MES <<Reloj>>
state "CONFIGURAR_ANIO" as CONFIGURAR_ANIO <<Reloj>>
state "CONFIGURAR_HORA" as CONFIGURAR_HORA <<Reloj>>
state "CONFIGURAR_MIN" as CONFIGURAR_MIN <<Reloj>>
state "CONFIGURAR_SEG" as CONFIGURAR_SEG <<Reloj>>

MENU_PRINCIPAL -down-> CONFIGURAR_DIA : Presionar encoder 1s
CONFIGURAR_DIA -down-> CONFIGURAR_MES : Presionar encoder
CONFIGURAR_MES -down-> CONFIGURAR_ANIO : Presionar encoder
CONFIGURAR_ANIO -left-> CONFIGURAR_HORA : Presionar encoder
CONFIGURAR_HORA -up-> CONFIGURAR_MIN : Presionar encoder
CONFIGURAR_MIN -up-> CONFIGURAR_SEG : Presionar encoder
CONFIGURAR_SEG -up-> MENU_PRINCIPAL : Presionar encoder (guardar)

' --- BLOQUE DERECHO: MENÚS DE CONFIGURACIÓN (Color Verde Pastel) ---
state "MENU_OPCIONES" as MENU_OPCIONES <<Opciones>>
state "SELECCIONAR_REFRIGERACION" as SELECCIONAR_REFRIGERACION <<Opciones>>
state "SELECCIONAR_REGION" as SELECCIONAR_REGION <<Opciones>>
state "SELECCIONAR_ESCALA" as SELECCIONAR_ESCALA <<Opciones>>

MENU_PRINCIPAL -down-> MENU_OPCIONES : Presionar encoder 3s
MENU_OPCIONES -down-> SELECCIONAR_REFRIGERACION : Girar y presionar
SELECCIONAR_REFRIGERACION -up-> MENU_PRINCIPAL : Guardar y volver

MENU_OPCIONES -down-> SELECCIONAR_REGION : Girar y presionar
SELECCIONAR_REGION -up-> MENU_PRINCIPAL : Guardar y volver

MENU_OPCIONES -down-> SELECCIONAR_ESCALA : Girar y presionar
SELECCIONAR_ESCALA -up-> MENU_PRINCIPAL : Guardar y volver

@enduml
