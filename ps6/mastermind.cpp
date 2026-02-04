#include <Arduino.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#include "mastermind.h"
#include "lcd_wrapper.h"

const int SPEAKER = A1;

int notes[] = {
    1318, 1318, 1318, 1046, 1318, 1568, 784,
    1046, 784, 659, 880, 987, 932, 880, 784,
    1318, 1568, 1750, 1396, 1568, 1318, 1046, 1174, 987,
    1046, 784, 659, 880, 987, 932, 880,
    784, 1318, 1568, 1750, 1396, 1568, 1318, 1046, 1174, 987,
    1568, 1480, 1396, 1244, 1318, 830, 880, 1046, 880, 1046, 1174,
    0, 1568, 1480, 1396, 1244, 1318, 2093, 2093, 2093,
    1568, 1480, 1396, 1244, 1318, 830, 880, 1046, 880, 1046, 1174, 1244, 1174, 1046,
};

int times[] = {
    150, 300, 150, 150, 300, 600, 600,
    450, 150, 300, 300, 150, 150, 300, 210,
    210, 150, 300, 150, 150, 300, 150, 150, 450,
    450, 150, 300, 300, 150, 150, 300,
    210, 210, 150, 300, 150, 150, 300, 150, 150, 450,
    150, 150, 150, 300, 150, 150, 150, 150, 150, 150, 150,
    0, 150, 150, 150, 300, 150, 300, 150, 600,
    150, 150, 150, 300, 150, 150, 150, 150, 150, 150, 150, 300, 450, 600,
};

int delays[] = {
    150, 300, 300, 150, 300, 600, 600,
    450, 450, 450, 300, 300, 150, 300, 210,
    210, 150, 300, 150, 300, 300, 150, 150, 450,
    450, 450, 450, 300, 300, 150, 300,
    210, 210, 150, 300, 150, 300, 300, 150, 150, 600,
    150, 150, 150, 300, 300, 150, 150, 300, 150, 150, 150,
    300, 150, 150, 150, 300, 300, 300, 150, 600,
    150, 150, 150, 300, 300, 150, 150, 300, 150, 150, 450, 450, 450, 1200,
};

void playVictoryMelody() {
    for (int i = 0; i < 75; i++) {
        tone(SPEAKER, notes[i], times[i]);
        delay(delays[i]);
    }
    noTone(SPEAKER);
}

char* generate_code(bool repeat, int length) {
    if (length < 1) {
        return NULL;
    }

    char possible_numbers[] = "0123456789";
    char* combination = (char*)malloc(length + 1);

    if (combination == NULL) {
        return NULL;
    }

    int position = 0;
    while (position < length) {
        int random_position = rand() % 10;
        if (possible_numbers[random_position] != ' ') {
            combination[position] = possible_numbers[random_position];
            if (!repeat) {
                possible_numbers[random_position] = ' ';
            }
            position++;
        }
    }

    combination[length] = '\0';
    return combination;
}

char change_number(char symbol) {
    int number = (int)(symbol - '0');
    return (char)(((number + 1) % 10) + '0');
}

void lights_greeting() {
    for (int j = 0; j < 3; j++) {
        for (int i = LED_BLUE_1; i <= LED_RED_4; i++) {
            digitalWrite(i, HIGH);
            delay(150);
            turn_off_leds();
        }
        delay(200);
    }
}

void turn_off_leds() {
    for (int i = LED_BLUE_1; i <= LED_RED_4; i++) {
        digitalWrite(i, LOW);
    }
}

void display_win() {
    lcd_clear();
    lcd_print_at(0, 0, "GGs");

    for (int i = LED_BLUE_1; i <= LED_RED_4; i++) {
        digitalWrite(i, HIGH);
    }

    playVictoryMelody();  // Воспроизведение мелодии при победе

    delay(5000);
    turn_off_leds();
    lcd_clear();
}

void display_lost(const char* secret) {
    char bottom_text[16];
    snprintf(bottom_text, sizeof(bottom_text), "ANS:%s", secret);

    lcd_clear();
    lcd_print_at(0, 0, "You lost.");
    lcd_print_at(0, 1, bottom_text);

    delay(3000);
    lcd_clear();
}

void play_game(char* secret) {
    const int max_guesses = 10;
    int guesses = 0;
    int delay_time = 250;
    char **guess_history = (char **)calloc(max_guesses, sizeof(char *));
    for (int i = 0; i < max_guesses; i++) {
        guess_history[i] = (char *)calloc(5, 1); // Allocate space for 4 digits and null terminator
    }

    char current_guess[] = "0000";
    int history_position = guesses - 1;

    lights_greeting();
    lcd_clear();

    while (guesses < max_guesses) {
        int led_a = 0;
        int led_b = 0;

        if (guesses > 0) {
            render_history(secret, guess_history, history_position);
        }

        while (analogRead(BTN_ENTER_PIN) < 1000) {
            if (digitalRead(BTN_1_PIN) == HIGH) {
                unsigned long pressed_time = millis();
                while (digitalRead(BTN_1_PIN) == HIGH) {
                    // History navigation logic
                    if (digitalRead(BTN_2_PIN) == HIGH) {
                        history_position -= 1;
                        if (history_position < 0) {
                            history_position = guesses - 1;
                        }
                        render_history(secret, guess_history, history_position);
                        delay(200);
                    } else if (digitalRead(BTN_3_PIN) == HIGH) {
                        history_position += 1;
                        if (history_position >= guesses) {
                            history_position = 0;
                        }
                        render_history(secret, guess_history, history_position);
                        delay(200);
                    }
                }
                unsigned long released_time = millis();
                if ((released_time - pressed_time) < delay_time) {
                    current_guess[0] = change_number(current_guess[0]);
                    delay(delay_time);
                }
            } else if (digitalRead(BTN_2_PIN) == HIGH) {
                current_guess[1] = change_number(current_guess[1]);
                delay(delay_time);
            } else if (digitalRead(BTN_3_PIN) == HIGH) {
                current_guess[2] = change_number(current_guess[2]);
                delay(delay_time);
            } else if (digitalRead(BTN_4_PIN) == HIGH) {
                current_guess[3] = change_number(current_guess[3]);
                delay(delay_time);
            }

            lcd_num(guesses + 1);
            lcd_print_at(0, 0, current_guess);
            lcd_print_at(0, 1, "ATT:");
        }

        delay(delay_time);
        get_score(secret, current_guess, &led_a, &led_b);

        if (led_a == 4) {
            display_win();
            break;
        } else {
            strcpy(guess_history[guesses], current_guess);
            guesses += 1;
            history_position = guesses - 1;
            lcd_clear();
            turn_off_leds();
            render_leds(led_a, led_b);
            memset(current_guess, '0', 4); // Reset current guess
        }
    }

    if (guesses == max_guesses) {
        display_lost(secret);
    }

    for (int i = 0; i < max_guesses; i++) {
        free(guess_history[i]);
    }
    free(guess_history);
}

void render_leds(const int peg_a, const int peg_b) {
    int red_led = LED_RED_1;
    for (int i = 0; i < peg_a; i++) {
        digitalWrite(red_led, HIGH);
        red_led += 2;
    }

    int blue_led = LED_BLUE_1;
    for (int i = 0; i < peg_b; i++) {
        digitalWrite(blue_led, HIGH);
        blue_led += 2;
    }
}

void render_history(char* secret, char** history, const int entry_nr) {
    int led_a = 0;
    int led_b = 0;

    // Display the previous attempt's guess at the top-right corner
    lcd_set_cursor(10, 0);
    lcd_print(history[entry_nr]);

    // Calculate the score for the previous guess
    get_score(secret, history[entry_nr], &led_a, &led_b);

    // Display the score at the bottom-right corner
    lcd_set_cursor(10, 1);
    lcd_num(entry_nr + 1);
    lcd_print(":");
    lcd_num(led_a);
    lcd_print("A");
    lcd_num(led_b);
    lcd_print("B");

    // Reset LEDs and render the corresponding LED states
    turn_off_leds();
    render_leds(led_a, led_b);
}

void get_score(const char* secret, const char* guess, int* peg_a, int* peg_b) {
    int secret_length = strlen(secret);
    char* secret_duplicate = (char *)calloc(secret_length + 1, 1);
    strcpy(secret_duplicate, secret);

    for (int i = 0; i < secret_length; i++) {
        if (secret_duplicate[i] == guess[i]) {
            secret_duplicate[i] = ' ';
            *peg_a += 1;
        }
    }

    for (int i = 0; i < secret_length; i++) {
        if (secret_duplicate[i] != ' ') {
            for (int j = 0; j < secret_length; j++) {
                if (i != j && secret_duplicate[i] == guess[j]) {
                    secret_duplicate[i] = ' ';
                    *peg_b += 1;
                    break;
                }
            }
        }
    }

    free(secret_duplicate);
}