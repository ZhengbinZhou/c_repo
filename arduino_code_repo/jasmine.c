//
// Created by Eddie on 25-3-29.
//
#include <avr/io.h>
#include <util/delay.h>

#define BUZZER_PIN PB1

void setup() {
    // 设置BUZZER_PIN为输出
    DDRB |= (1 << BUZZER_PIN);
}

void playTone(uint16_t frequency, uint16_t duration) {
    uint16_t delay = 1000000 / frequency / 2;
    uint16_t cycles = (frequency * duration) / 1000;

    for (uint16_t i = 0; i < cycles; i++) {
        PORTB |= (1 << BUZZER_PIN);  // 设置引脚高电平
        _delay_us(delay);
        PORTB &= ~(1 << BUZZER_PIN); // 设置引脚低电平
        _delay_us(delay);
    }
}

void playJasmine() {
    // 定义《茉莉花》的音符和时长
    uint16_t melody[] = {
        262, 294, 330, 349, 392, 440, 494, 523, // C4, D4, E4, F4, G4, A4, B4, C5
        523, 494, 440, 392, 349, 330, 294, 262, // C5, B4, A4, G4, F4, E4, D4, C4
        330, 349, 392, 440, 494, 523, 587, 659, // E4, F4, G4, A4, B4, C5, D5, E5
        659, 587, 523, 494, 440, 392, 349, 330  // E5, D5, C5, B4, A4, G4, F4, E4
    };
    uint16_t durations[] = {
        500, 500, 500, 500, 500, 500, 500, 500, // 每个音符持续500ms
        500, 500, 500, 500, 500, 500, 500, 500, // 每个音符持续500ms
        500, 500, 500, 500, 500, 500, 500, 500, // 每个音符持续500ms
        500, 500, 500, 500, 500, 500, 500, 500  // 每个音符持续500ms
    };

    for (uint8_t i = 0; i < sizeof(melody) / sizeof(melody[0]); i++) {
        playTone(melody[i], durations[i]);
        _delay_ms(50); // 每个音符之间的间隔
    }
}

int main() {
    setup();

    while (1) {
        playJasmine(); // 播放《茉莉花》
        _delay_ms(1000); // 播放完后延迟1秒
    }

    return 0;
}//hello