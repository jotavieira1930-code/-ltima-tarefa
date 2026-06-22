#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"
#include "buzzer_pwm.h"
#include "ssd1306.h"

#define I2C_PORT i2c1
#define SDA_PIN 14
#define SCL_PIN 15

ssd1306_t display_pwm;

// Notas musicais da trilha de Star Wars
const uint star_wars_notes[] = {
    330, 330, 330, 262, 392, 523, 330, 262, 392, 523, 330, 659, 659, 659, 698, 523,
    415, 349, 330, 262, 392, 523, 330, 262, 392, 523, 330, 659, 659, 659, 698, 523,
    415, 349, 330, 523, 494, 440, 392, 330, 659, 784, 659, 523, 494, 440, 392, 330,
    659, 659, 330, 784, 880, 698, 784, 659, 523, 494, 440, 392, 659, 784, 659, 523,
    494, 440, 392, 330, 659, 523, 659, 262, 330, 294, 247, 262, 220, 262, 330, 262,
    330, 294, 247, 262, 330, 392, 523, 440, 349, 330, 659, 784, 659, 523, 494, 440,
    392, 659, 784, 659, 523, 494, 440, 392
};

// Duração de cada nota (ms)
const uint note_duration[] = {
    500, 500, 500, 350, 150, 300, 500, 350, 150, 300, 500, 500, 500, 500, 350, 150,
    300, 500, 500, 350, 150, 300, 500, 350, 150, 300, 650, 500, 150, 300, 500, 350,
    150, 300, 500, 150, 300, 500, 350, 150, 300, 650, 500, 350, 150, 300, 500, 350,
    150, 300, 500, 500, 500, 500, 350, 150, 300, 500, 500, 350, 150, 300, 500, 350,
    150, 300, 500, 350, 150, 300, 500, 500, 350, 150, 300, 500, 500, 350, 150, 300
};

// Configura o PWM no pino especificado
void pwm_init_buzzer(uint pin) {
    gpio_set_function(pin, GPIO_FUNC_PWM);
    uint slice_num = pwm_gpio_to_slice_num(pin);
    pwm_config config = pwm_get_default_config();
    pwm_config_set_clkdiv(&config, 4.0f); // Ajuste da frequência do PWM
    pwm_init(slice_num, &config, true);
    pwm_set_gpio_level(pin, 0); // Inicialmente desliga o buzzer
}

// Reproduz uma única nota
void play_tone(uint pin, uint frequency, uint duration_ms) {
    if (frequency == 0) { // Pausa
        sleep_ms(duration_ms);
        return;
    }

    uint slice_num = pwm_gpio_to_slice_num(pin);
    uint32_t clock_freq = clock_get_hz(clk_sys);
    uint32_t top = clock_freq / frequency;

    pwm_set_wrap(slice_num, top);
    pwm_set_gpio_level(pin, top / 2); // Ajuste do duty cycle para 50%

    sleep_ms(duration_ms);

    pwm_set_gpio_level(pin, 0); // Desliga o som
    sleep_ms(50); // Pequena pausa entre notas
}

// Executa a trilha de Star Wars
void play_star_wars(uint pin) {
    i2c_init(I2C_PORT, 400000);
    gpio_set_function(SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(SDA_PIN);
    gpio_pull_up(SCL_PIN);

    ssd1306_init(&display_pwm, 128, 64, 0x3C, I2C_PORT);
    ssd1306_clear(&display_pwm);
    ssd1306_draw_string(&display_pwm, 0, 0, 1, "Buzzer PWM");
    ssd1306_show(&display_pwm);

    const size_t notes_count = sizeof(star_wars_notes) / sizeof(star_wars_notes[0]);
    const size_t durations_count = sizeof(note_duration) / sizeof(note_duration[0]);
    const size_t melody_count = notes_count < durations_count ? notes_count : durations_count;

    for (size_t i = 0; i < melody_count; i++) {
        if (gpio_get(22) == 0) { // Se o botão for pressionado, interrompe a reprodução
            pwm_set_gpio_level(pin, 0);
            return;
        }
        play_tone(pin, star_wars_notes[i], note_duration[i]);
    }
}
