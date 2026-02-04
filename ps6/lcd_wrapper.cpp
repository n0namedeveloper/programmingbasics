#include <Arduino.h>

#include <LiquidCrystal_I2C.h>
#include "lcd_wrapper.h"

LiquidCrystal_I2C lcd(0x27, 16, 2);

void welcome_text() {
    for (int percent = 0; percent <= 100; percent += 1) {
        char loading_text[16];
        snprintf(loading_text, sizeof(loading_text), "Loading... %d%%", percent);
        lcd_print_at(0, 0, loading_text);
        delay(10); 
    }

    lcd_clear();
}

void lcd_init() {
  lcd.init();
  lcd.backlight();
  welcome_text();
}

void lcd_clear() {
  lcd.clear();
}

void lcd_set_cursor(int y, int x) {
  lcd.setCursor(y, x);
}

void lcd_print(char* text) {
  lcd.print(text);
}

void lcd_num(int num) {
  lcd.print(num);
}


void lcd_print_at(int y, int x, char* text) {
  lcd_set_cursor(y, x);
  lcd_print(text);
}