#include "pico/stdlib.h"
#include <stdio.h>
#include "hardware/i2c.h"
#include "ssd1306.h"
#include "hardware/adc.h"
#include "hardware/pwm.h"
#include "joystick_led.h"
#include "buzzer_pwm.h"
#include "led_rgb.h"

#define I2C_PORT i2c1
#define SDA_PIN 14
#define SCL_PIN 15
#define NAV_DELAY 300
#define NAV_REPEAT 150
#define BUZZER_PIN 21

const char *itens_menu[] = {"1. Joystick LED", "2. Buzzer PWM", "3. LED RGB"};
const int menu_size = 3;
int opcoes_menu = 0;
ssd1306_t display;

void setup_joystick() {
    adc_init();
    adc_gpio_init(26);
    adc_gpio_init(27);
    gpio_init(22);
    gpio_set_dir(22, GPIO_IN);
    gpio_pull_up(22);
}

void joystick_read_axis(uint16_t *vrx_value, uint16_t *vry_value) {
    adc_select_input(1);
    sleep_us(2);
    *vrx_value = adc_read();
    adc_select_input(0);
    sleep_us(2);
    *vry_value = adc_read();
}

void mostrar_menu() {
    ssd1306_clear(&display);
    for (int i = 0; i < menu_size; i++) {
        if (i == opcoes_menu) ssd1306_draw_string(&display, 0, i * 10, 1, "> ");
        ssd1306_draw_string(&display, 10, i * 10, 1, itens_menu[i]);
    }
    ssd1306_show(&display);
}

void executar_menu() {
    sleep_ms(200);
    if (opcoes_menu == 0) joystick_led_program();
    else if (opcoes_menu == 1) {
        pwm_init_buzzer(BUZZER_PIN);
        play_star_wars(BUZZER_PIN);
    } else if (opcoes_menu == 2) rgb_led_program();
}

void joystick_pressionado() {
    if (gpio_get(22) == 0) {
        executar_menu();
        sleep_ms(50);
    }
}

void navegar_menu(uint16_t vry_value) {
    static uint32_t last_nav_time = 0;
    static bool navigating = false;
    uint32_t current_time = to_ms_since_boot(get_absolute_time());
    if (vry_value < 1500) {
        if (!navigating || (current_time - last_nav_time > NAV_REPEAT)) {
            opcoes_menu = (opcoes_menu + 1) % menu_size;
            last_nav_time = current_time;
            navigating = true;
        }
    } else if (vry_value > 2500) {
        if (!navigating || (current_time - last_nav_time > NAV_REPEAT)) {
            opcoes_menu = (opcoes_menu - 1 + menu_size) % menu_size;
            last_nav_time = current_time;
            navigating = true;
        }
    } else navigating = false;
}

int main() {
    i2c_init(I2C_PORT, 400000);
    gpio_set_function(SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(SDA_PIN);
    gpio_pull_up(SCL_PIN);
    ssd1306_init(&display, 128, 64, 0x3C, I2C_PORT);
    setup_joystick();
    uint16_t vrx_value, vry_value;
    while (true) {
        joystick_read_axis(&vrx_value, &vry_value);
        navegar_menu(vry_value);
        mostrar_menu();
        joystick_pressionado();
        sleep_ms(150);
    }
    return 0;
}