#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "bmp.h"
#include "playfair.h"

int main()
{


        char *encrypted_p, *decrypted_p;
        encrypted_p = playfair_encrypt("SeCReT", "Hello world");
        decrypted_p = playfair_decrypt("SeCReT", encrypted_p);
        free(encrypted_p);
        free(decrypted_p);
        unsigned char *encrypted_text_bmp = bmp_encrypt("hello", "Hello world!");
        char *decrypted_text_bmp = bmp_decrypt("hello", encrypted_text_bmp);
    printf("%s", encrypted_text_bmp);
        free(encrypted_text_bmp);
        free(decrypted_text_bmp);


    return 0;
}





























//char* playfair_encrypt(const char* key, const char* text) {
//
//    if (key == NULL || text == NULL) {
//        return NULL;
//    }
//
//    int k = 0;
//    int i, j;
//    int f = 0;
//    int i_copy, j_copy = 0;
//
//
//    char alphabet[25] = ALPHA;
//
//    char matrix[5][5];
//
//    int keyword_len = strlen(key);
//    char key_mod[keyword_len];
//    strcpy(key_mod, key);
//    int len2 = strlen(text);
//
//    //проверка ключа
//    for (i = 0; i < keyword_len; i++) {
//        for (j = i + 1; j < keyword_len; j++) {
//            // Если символы совпадают, то удаляем повторяющийся
//            if (key[i] == key[j]) {
//                key_mod[j] = '\0';
//            }
//        }
//    }
//
//// поднимаем в верхний реестр
//    char upperkey[keyword_len];
//    for(int i = 0; i<keyword_len; i++){
//        upperkey[i] = toupper(key_mod[i]);
//    }
//
//
//
//    //исключаем ключ из алфавита
//    for (i = 0; i < keyword_len; i++) {
//        for (j = 0; j < 25; j++) {
//            if (alphabet[j] == key_mod[i]) {
//                alphabet[j] = '\0';
//                break;
//            }
//        }
//    }
//
//
//
//
//
//
//
//    //заполняем ключ
//
//
//    for (i = 0; i < 5; i++) {
//        if(f>=keyword_len){
//            break;
//        }
//        for (j = 0; j < 5; j++) {
//            if(f<keyword_len) {
//                if(upperkey[f] != '\0'){
//                    matrix[i][j] = upperkey[f];
//                }
//                f++;
//            }else{
//
//                i_copy = i;
//                j_copy = j;
//                break;
//            }
//        }
//    }
//
//    for (i = 0; i < 5; i++) {
//        for (j = 0; j < 5; j++) {
//            printf("%c ", matrix[i][j]);
//        }
//        printf("\n");
//    }
//    //заполняем остаток алфавита
//
//
//    for (i = i_copy; i < 5; i++) {
//
//        for (j = j_copy; j < 5; j++) {
//
//                matrix[i][j] = alphabet[k++];
//
//        }
//    }

    //выводим
//    for (i = 0; i < 5; i++) {
//        for (j = 0; j < 5; j++) {
//            printf("%c ", matrix[i][j]);
//        }
//        printf("\n");
//    }










































