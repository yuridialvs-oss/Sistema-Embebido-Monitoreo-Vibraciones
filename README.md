# SEMV — Sistema Embebido de Monitoreo de Vibraciones

Proyecto académico de un sistema embebido de monitoreo de vibración y temperatura basado en Arduino UNO R3.

## Objetivo
Adquirir señales de un acelerómetro MPU6050 y un termistor NTC, mostrar las mediciones en una pantalla LCD I2C y activar indicadores visuales y acústicos cuando se detecten condiciones de alerta o una falla de sensor.

## Hardware considerado
- Arduino UNO R3 (ATmega328P)
- Acelerómetro MPU6050 (I2C, dirección 0x68)
- Pantalla LCD 16x2 con interfaz I2C (dirección 0x27)
- Termistor NTC conectado a A1
- LED verde en D3 y LED rojo en D4
- Buzzer en D5
- Botón de paro en D2 (INT0, INPUT_PULLUP)

## Asignación de pines
| Señal | Pin |
|---|---|
| NTC | A1 |
| Paro de emergencia | D2 |
| LED verde | D3 |
| LED rojo | D4 |
| Buzzer | D5 |
| I2C SDA / SCL | A4 / A5 |

## Firmware
El archivo `firmware/SEMV.ino` contiene el programa para Arduino. Utiliza Timer1 como base de tiempo, lectura I2C del MPU6050, cálculo de temperatura mediante ecuación Beta para el NTC, LCD y alertas.

## Criterios de interpretación
La magnitud de vibración se calcula como la desviación de la aceleración total respecto de 1 g. Es una métrica didáctica de demostración, no un cálculo RMS ni una medición industrial calibrada. Los umbrales deben calibrarse y validarse antes de cualquier uso en maquinaria real.

## Estado del proyecto
La lógica se verificó mediante simulación en Wokwi. El esquemático y la propuesta de distribución de PCB se trabajaron en KiCad. No se declara un prototipo físico construido ni una PCB liberada para fabricación.

## Dependencias
- Arduino core para Arduino UNO
- Librería `Wire` (incluida en el entorno Arduino)
- Librería `LiquidCrystal_I2C`

## Historial
Los cambios del firmware y la documentación se registran mediante commits en este repositorio.
