#include "stdbool.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "hof.h"



int load(struct player list[]) {
    FILE* file = fopen(HOF_FILE, "r");
    if (file == NULL) {
        return -1;
    }

    int count = 0;
    while (count < 10 && fscanf(file, "%29s %d", list[count].name, &list[count].score) == 2) {
        count++;
    }

    fclose(file);

    // Сортируем игроков по убыванию их очков
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (list[j].score < list[j + 1].score || (list[j].score == list[j + 1].score && strcmp(list[j].name, list[j + 1].name) > 0)) {
                struct player temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }

    return count;
}

bool save(const struct player list[], int size) {
    FILE* file = fopen(HOF_FILE, "w");
    if (file == NULL) {
        return false;
    }

    for (int i = 0; i < size; i++) {
        fprintf(file, "%s %d\n", list[i].name, list[i].score);
    }

    fclose(file);
    return true;
}



//bool add_player(struct player list[], int* size, const struct player new_player) {
//    if (*size >= 10 && new_player.score <= list[9].score) {
//        // Если список полон и счет нового игрока не выше самого низкого, не добавляем его.
//        return false;
//    }
//
//    // Находим позицию для вставки нового игрока.
//    int insert_pos = 0;
//    for (; insert_pos < *size; ++insert_pos) {
//        if (new_player.score > list[insert_pos].score ||
//            (new_player.score == list[insert_pos].score && strcmp(new_player.name, list[insert_pos].name) < 0)) {
//            break;
//        }
//    }
//
//    // Сдвигаем существующих игроков, чтобы освободить место для нового.
//    for (int j = *size < 10 ? *size : 9; j > insert_pos; --j) {
//        list[j] = list[j-1];
//    }
//
//    // Вставляем нового игрока.
//    list[insert_pos] = new_player;
//    if (*size < 10) {
//        (*size)++;
//    }
//
//    return true;
//}

bool add_player(struct player list[], int* size, const struct player player) {
    int i;

    // If the list is empty, add the player directly
    if (*size == 0) {
        list[0] = player;
        (*size)++;
        return true;
    }

    // Find the correct position to insert the new player based on score and name
    for (i = 0; i < *size; i++) {
        if (player.score > list[i].score ||
            (player.score == list[i].score && strcmp(player.name, list[i].name) > 0)) { // change <= to >
            break;
        }
    }

    // If the hall of fame is full and the new player's score is lower than the lowest score, return false
    if (*size == 10 && player.score < list[*size - 1].score) {
        return false;
    }

    // Shift existing players to make room for the new player, if necessary
    if (i <= *size) {
        for (int j = *size; j > i; j--) {
            list[j] = list[j - 1];
        }
        list[i] = player;
        if (*size < 10) {
            (*size)++;
        }
        return true;
    }

    return false;
}