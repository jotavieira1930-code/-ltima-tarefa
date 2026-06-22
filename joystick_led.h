// joystick_led.h
#ifndef JOYSTICK_LED_H
#define JOYSTICK_LED_H

#include <stdint.h>

// Declarações das variáveis
extern const int VRX; // Pino do eixo X do joystick
extern const int VRY; // Pino do eixo Y do joystick

void joystick_led_program(); // Função para executar o programa do joystick LED
void setup_joystick();       // Função para configurar o joystick

#endif // JOYSTICK_LED_H