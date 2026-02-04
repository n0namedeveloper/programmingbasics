#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdio.h>

char* playfair_encrypt(const char* key, const char* text) {


    // проверка на нулл
    if (!key || !text) {

        return NULL;

    }

    size_t key_len = strlen(key);

    //переводим ключ в верхний реестр
    char* key_upper = malloc(key_len + 1);

    for (size_t i = 0; i < key_len; i++) {

        key_upper[i] = toupper((unsigned char)key[i]);

    }

    key_upper[key_len] = '\0';

    //убираем дубликаты букв из ключа

    size_t j = 0;

    for (size_t i = 0; i < strlen(key_upper); i++) {


        if (i == 0 || key_upper[i] != key_upper[i-1]) {

            key_upper[j++] = key_upper[i];

        }

    }

    key_upper[j] = '\0';

    for(int i = 0; i<key_len; i++){
        printf("%c",key_upper[i]);
    }

    char matrix[5][5];

    memset(matrix, 0, sizeof(matrix));


    int text_len = strlen(text);


    if (key_len < 25) {

        char* new_key = malloc(sizeof(char) * (key_len + 26));

        strcpy(new_key, key);

        for (int i = 0; i < 26; i++) {

            if (strchr(new_key, 'A' + i) == NULL) {

                new_key[key_len++] = 'A' + i;

            }

        }

        for(int i = 0; i<key_len; i++){
            new_key[i] = toupper(key[i]);
        }

        key = key_upper;


    }

    int SIZE = 5;
//    int key_count = 0;

    if (j < SIZE*SIZE) {

        for (size_t i = j; i < SIZE*SIZE; i++) {

            key_upper[i] = 'X';

        }

    }



    for (size_t i = 0; i < SIZE; i++) {

        for (size_t j = 0; j < SIZE; j++) {

            matrix[i][j] = key_upper[i*SIZE + j];

        }

    }


    char* encrypted_text = malloc(sizeof(char) * (text_len * 2 + 1));

    int encrypted_text_len = 0;


    for (int i = 0; i < text_len; i++) {

        char c1 = text[i];

        char c2 = (i + 1 < text_len) ? text[i + 1] : 'X';


        if (c1 == ' ') {

            continue;

        }


        int row1 = -1, col1 = -1, row2 = -1, col2 = -1;

        for (int i = 0; i < 5; i++) {

            for (int j = 0; j < 5; j++) {

                if (matrix[i][j] == c1) {

                    row1 = i;

                    col1 = j;

                }

                if (matrix[i][j] == c2) {

                    row2 = i;

                    col2 = j;

                }

            }

        }


        if (row1 == row2) {

            encrypted_text[encrypted_text_len++] = matrix[row1][(col1 + 1) % 5];

            encrypted_text[encrypted_text_len++] = matrix[row2][(col2 + 1) % 5];

        } else if (col1 == col2) {

            encrypted_text[encrypted_text_len++] = matrix[(row1 + 1) % 5][col1];

            encrypted_text[encrypted_text_len++] = matrix[(row2 + 1) % 5][col2];

        } else {

            encrypted_text[encrypted_text_len++] = matrix[row1][col2];

            encrypted_text[encrypted_text_len++] = matrix[row2][col1];

        }

    }

    encrypted_text[encrypted_text_len] = '\0';


    return encrypted_text;

}

char* playfair_decrypt(const char* key, const char* text){
    if (!key || !text) {

        return NULL;

    }
    return 0;
}

