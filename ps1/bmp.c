#include "bmp.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>





char* reverse(const char* text) {

  if (text == NULL) {

    return NULL;

  }


  int len = strlen(text);


  char* reversed = malloc(len + 1);


  for (int i = 0, j = len - 1; i < len; i++, j--) {

    reversed[i] = toupper(text[j]);

  }

  reversed[len] = '\0';

  return reversed;
}


char* vigenere_encrypt(const char* key, const char* text) {

    if ( key == NULL || text == NULL || key[0] == '\0' || text[0] == '\0'){ return NULL;}
    size_t key_len = strlen(key);

    size_t text_len = strlen(text);


    // Check if the key contains any non-alphabetic characters
    for (size_t i = 0; i < key_len; i++) {
        if (!isalpha(key[i])) {
            return NULL;
        }
    }


    char* encrypted_text = (char*)malloc((text_len + 1) * sizeof(char));


    if (encrypted_text == NULL) {


        return NULL;


    }


    size_t key_index = 0;


    for (size_t i = 0; i < text_len; i++) {


        char c = toupper(text[i]);


        if (isalpha(c) == 0) {


            encrypted_text[i] = c;


            continue;


        }



        char k = toupper(key[key_index]);



        int offset = (c - 'A' + k - 'A') % 26;


        encrypted_text[i] = offset + 'A';


        key_index = (key_index + 1) % key_len;


    }


    encrypted_text[text_len] = '\0';



    return encrypted_text;


}

// Функция на дешифрование текста с помощью Виженера
char* vigenere_decrypt(const char* key, const char* encrypted_text) {
    if ( key == NULL || encrypted_text == NULL || key[0] == '\0' || encrypted_text[0] == '\0'){ return NULL;}


    size_t key_len = strlen(key);


    size_t encrypted_text_len = strlen(encrypted_text);



    // Check if the key contains any non-alphabetic characters

    for (size_t i = 0; i < key_len; i++) {

        if (!isalpha(key[i])) {

            return NULL;

        }

    }



    char* decrypted_text = (char*)malloc((encrypted_text_len + 1) * sizeof(char));



    if (decrypted_text == NULL) {



        return NULL;



    }



    size_t key_index = 0;



    for (size_t i = 0; i < encrypted_text_len; i++) {



        char c = toupper(encrypted_text[i]);



        if (isalpha(c) == 0) {



            decrypted_text[i] = c;



            continue;



        }


        char k = toupper(key[key_index]);


        int offset = (c - k) % 26;
        if (offset < 0) {

            offset += 26;

        }
        decrypted_text[i] = offset + 'A';

        key_index = (key_index + 1) % key_len;
    }
    decrypted_text[encrypted_text_len] = '\0';
    return decrypted_text;
}


unsigned char* bit_encrypt(const char* text) {

    if (text == NULL) {
        return NULL;
    }

    // Определяем длину текста
    size_t length = strlen(text);

    // Выделяем память под зашифрованный текст
    unsigned char* encrypted = malloc(length * sizeof(unsigned char));
    if (!encrypted) {
        return NULL;
    }

    // Цикл по всем символам текста
    for (size_t i = 0; i < length; i++) {
        // Получаем ASCII значение текущего символа
        unsigned char ascii_value = text[i];

        // Делим значение на две половины
        unsigned char first_half = (ascii_value & 0xF0) >> 4; // Старшие 4 бита
        unsigned char second_half = (ascii_value & 0x0F);     // Младшие 4 бита

        // Меняем биты местами в первой половине (интегрированный функционал swap_bits)
        first_half = ((first_half & 0x1) << 1) | ((first_half & 0x2) >> 1) |
                     ((first_half & 0x4) << 1) | ((first_half & 0x8) >> 1);

        // Выполняем операцию XOR между новой первой половиной и второй половиной
        second_half ^= first_half;

        // Соединяем половины в один байт
        encrypted[i] = (first_half << 4) | second_half;
    }

    return encrypted;
}

char* bit_decrypt(const unsigned char* text) {

    if (text == NULL) {
        return NULL;
    }

    // Определяем длину зашифрованного текста
    size_t length = strlen((const char*)text);

    // Выделяем память под расшифрованный текст
    char* decrypted = malloc(length + 1); // +1 для нуль-терминатора
    if (!decrypted) {
        return NULL;
    }

    // Цикл по всем символам зашифрованного текста
    for (size_t i = 0; i < length; i++) {
        // Получаем зашифрованный байт
        unsigned char encrypted_byte = text[i];

        // Делим значение на две половины
        unsigned char first_half = (encrypted_byte & 0xF0) >> 4; // Старшие 4 бита
        unsigned char second_half = (encrypted_byte & 0x0F);     // Младшие 4 бита

        // Выполняем операцию XOR между первой половиной и второй половиной
        first_half ^= second_half;

        // Меняем биты местами в первой половине (интегрированный функционал swap_bits)
        first_half = ((first_half & 0x1) << 3) | ((first_half & 0x2) << 1) |
                     ((first_half & 0x4) >> 1) | ((first_half & 0x8) >> 3);

        // Соединяем половины в один байт
        decrypted[i] = (first_half << 4) | second_half;
    }

    // Добавляем нуль-терминатор
    decrypted[length] = '\0';

    return decrypted;
}

unsigned char* bmp_encrypt(const char* key, const char* text) {
    char* reversed = reverse(text);
    if (!reversed) return NULL;

    char* vigenere_encrypted = vigenere_encrypt(key, reversed);
    free(reversed);
    if (!vigenere_encrypted) return NULL;

    unsigned char* bit_encrypted = bit_encrypt(vigenere_encrypted);
    free(vigenere_encrypted);
    return bit_encrypted;
}

char* bmp_decrypt(const char* key, const unsigned char* text) {
    char* bit_decrypted = bit_decrypt(text);
    if (!bit_decrypted) return NULL;

    char* vigenere_decrypted = vigenere_decrypt(key, bit_decrypted);
    free(bit_decrypted);
    if (!vigenere_decrypted) return NULL;

    char* reversed = reverse(vigenere_decrypted);
    free(vigenere_decrypted);
    return reversed;
}



