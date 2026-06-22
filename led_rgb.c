// led_rgb.c
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "led_rgb.h"
#include "ssd1306.h"

#define I2C_PORT i2c1
#define SDA_PIN 14
#define SCL_PIN 15

ssd1306_t display_led;

const uint LED = 12;            // Pino do LED conectado
const uint16_t PERIOD_LED = 2000;   // Período do PWM (valor máximo do contador)
const float DIVIDER_PWM_LED = 16.0; // Divisor fracional do clock para o PWM
const uint16_t LED_STEP = 100;  // Passo de incremento/decremento para o duty cycle do LED
uint16_t led_level = 100;       // Nível inicial do PWM (duty cycle)

void setup_rgb_led() {
    uint slice;
    gpio_set_function(LED, GPIO_FUNC_PWM); // Configura o pino do LED para função PWM
    slice = pwm_gpio_to_slice_num(LED);    // Obtém o slice do PWM associado ao pino do LED
    pwm_set_clkdiv(slice, DIVIDER_PWM_LED);    // Define o divisor de clock do PWM
    pwm_set_wrap(slice, PERIOD_LED);           // Configura o valor máximo do contador (período do PWM)
    pwm_set_gpio_level(LED, led_level);    // Define o nível inicial do PWM para o pino do LED
    pwm_set_enabled(slice, true);          // Habilita o PWM no slice correspondente
}

void rgb_led_program() {
    i2c_init(I2C_PORT, 400000);
    gpio_set_function(SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(SDA_PIN);
    gpio_pull_up(SCL_PIN);

    // Inicializando o display OLED
    ssd1306_init(&display_led, 128, 64, 0x3C, I2C_PORT);
    ssd1306_clear(&display_led);
    ssd1306_draw_string(&display_led, 0, 0, 1, "LED RGB");
    ssd1306_draw_string(&display_led, 30, 15, 1.8, "Bem-vindos!");
    ssd1306_draw_string(&display_led, 30, 25, 1.8, "Embarcatech");
    ssd1306_show(&display_led);

    setup_rgb_led(); // Configura o LED RGB

    uint up_down = 1; // Variável para controlar se o nível do LED aumenta ou diminui
    bool button_pressed = false;

    while (true) {
        // Verifica o botão a cada 100 ms
        for (int i = 0; i < 10; i++) { // Divide o 1 segundo em 10 intervalos de 100 ms
            if (gpio_get(22) == 0) { // Verifica se o botão foi pressionado
                if (!button_pressed) { // Evita múltiplas detecções
                    button_pressed = true;
                    pwm_set_gpio_level(LED, 0); // Desliga o LED
                    return; // Sai da função e volta ao menu
                }
            } else {
                button_pressed = false; // Reseta o estado do botão
            }
            sleep_ms(100); // Intervalo de verificação reduzido
        }

        // Atualiza o brilho do LED
        if (up_down) {
            led_level += LED_STEP; // Incrementa o nível do LED
            if (led_level >= PERIOD_LED)
                up_down = 0; // Muda direção para diminuir
        } else {
            led_level -= LED_STEP; // Decrementa o nível do LED
            if (led_level <= LED_STEP)
                up_down = 1; // Muda direção para aumentar
        }

        pwm_set_gpio_level(LED, led_level); // Aplica o novo nível
    }
}