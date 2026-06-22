// buzzer_pwm.h
#ifndef BUZZER_PWM_H
#define BUZZER_PWM_H

#include <stdint.h>

void pwm_init_buzzer(uint pin); // Inicializa o PWM no pino do buzzer
void play_tone(uint pin, uint frequency, uint duration_ms); // Toca uma nota
void play_star_wars(uint pin); // Toca a música Star Wars

#endif // BUZZER_PWM_H