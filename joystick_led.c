// joystick_led.c
#include <stdio.h>
#include "hardware/adc.h"
#include "hardware/pwm.h"
#include "pico/stdlib.h"
#include "joystick_led.h"
#include "ssd1306.h"

#define I2C_PORT i2c1
#define SDA_PIN 14
#define SCL_PIN 15

// Definições das variáveis
const int VRX = 26;          // Pino de leitura do eixo X do joystick
const int VRY = 27;          // Pino de leitura do eixo Y do joystick
const int LED_B = 13;        // Pino para controle do LED azul via PWM
const int LED_R = 11;        // Pino para controle do LED vermelho via PWM
const float DIVIDER_PWM = 16.0; // Divisor fracional do clock para o PWM
const uint16_t PERIOD = 4096; // Período do PWM (valor máximo do contador)

ssd1306_t oled;

void setup_joystick_led() {
    adc_init();
    adc_gpio_init(VRX);
    adc_gpio_init(VRY);
}

void setup_pwm_led(uint led) {
    gpio_set_function(led, GPIO_FUNC_PWM);
    uint slice = pwm_gpio_to_slice_num(led);
    pwm_set_clkdiv(slice, DIVIDER_PWM);
    pwm_set_wrap(slice, PERIOD);
    pwm_set_enabled(slice, true);
}

void joystick_led_program() {
    i2c_init(I2C_PORT, 400000);
    gpio_set_function(SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(SDA_PIN);
    gpio_pull_up(SCL_PIN);

    // Inicializando o display OLED
    ssd1306_init(&oled, 128, 64, 0x3C, I2C_PORT);


    setup_joystick();
    setup_pwm_led(LED_B);
    setup_pwm_led(LED_R);

    uint16_t vrx_value, vry_value;

    // Exibir uma mensagem na tela OLED ao entrar no programa
    ssd1306_clear(&oled);
    ssd1306_draw_string(&oled, 0, 0, 1, "Joystick LED");
    ssd1306_show(&oled);

    while (1) {
        // Verifica se o botão do joystick foi pressionado
        if (gpio_get(22) == 0) {
            sleep_ms(500);
            pwm_set_gpio_level(LED_B, 0); // Ajusta o brilho do LED azul
            pwm_set_gpio_level(LED_R, 0);
            return; // Sai da função e volta ao menu
        }

        adc_select_input(0); // Eixo X
        sleep_us(2);
        vrx_value = adc_read();

        adc_select_input(1); // Eixo Y
        sleep_us(2);
        vry_value = adc_read();

        pwm_set_gpio_level(LED_B, vrx_value); // Ajusta o brilho do LED azul
        pwm_set_gpio_level(LED_R, vry_value); // Ajusta o brilho do LED vermelho

        sleep_ms(100); // Delay para evitar leituras muito rápidas
    }
}