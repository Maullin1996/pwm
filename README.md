# Blick

Proyecto Arduino para controlar dos motores con un puente H L298N.

## Descripción

Este repositorio contiene el código para encender/apagar los motores, cambiar el giro con botones y controlar la velocidad mediante un potenciómetro conectado a `A0`.

## Estructura

- `src/main.cpp` - Código principal de Arduino.
- `platformio.ini` - Configuración de PlatformIO.
- `assets/1.png` - Imagen del montaje.

## Pines utilizados

- `IN1` = 13
- `IN2` = 12
- `IN3` = 11
- `IN4` = 10
- `ENA` = 9
- `ENB` = 6
- `A0` = Potenciómetro (control de velocidad)
- `8` = Botón encender
- `7` = Botón apagar
- `5` = Botón giro izquierda
- `4` = Botón giro derecha

## Funcionamiento

- Presionar el botón de encender hace que los motores inicien.
- Presionar el botón de apagar detiene los motores.
- Los botones de giro cambian la dirección del motor.
- El potenciómetro en `A0` ajusta la velocidad PWM de ambos motores.

## Uso

1. Conecta el Arduino al puente H L298N siguiendo los pines indicados.
2. Coloca el potenciómetro entre `5V`, `GND` y `A0`.
3. Sube el código con PlatformIO.
4. Usa los botones para encender/apagar y cambiar la dirección del giro.

## Imagen del montaje

![Montaje del circuito](assets/1.png)
