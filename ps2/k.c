#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "k.h"

void add_random_tile(struct game *game){
    int row, col;
    // find random, but empty tile
    do{
        row = rand() % SIZE;
        col = rand() % SIZE;
    }while(game->board[row][col] != ' ');

    // place to the random position 'A' or 'B' tile
    if(rand() % 2 == 0){
        game->board[row][col] = 'A';
    }else{
        game->board[row][col] = 'B';
    }
}


bool is_game_won(const struct game game) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (game.board[i][j] == 'K') {
                return true;
            }
        }
    }
    return false;
}


bool is_move_possible(const struct game game) {
    // Kontrola pre prázdne miesto
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game.board[i][j] == ' ') {
                return true;
            }
        }
    }

    // Kontrola pre rovnaké písmená vedľa seba
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE - 1; j++) {
            if (game.board[i][j] == game.board[i][j + 1] || game.board[j][i] == game.board[j + 1][i]) {
                return true;
            }
        }
    }

    return false;
}

bool update(struct game *game, int dy, int dx) {
    if ((dy != -1 && dy != 0 && dy != 1) || (dx != -1 && dx != 0 && dx != 1)) {
        return false;
    }

    // If dy and dx are both 0, no movement happens
    if (dy == 0 && dx == 0) {
        return false;
    }

    char temp[4][4];
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            temp[i][j] = game->board[i][j];
        }
    }

    if (dy == -1) {
        for (int j = 0; j < 4; j++) {
            int k = 0;
            for (int i = 0; i < 4; i++) {
                if (temp[i][j] != ' ') {
                    game->board[k][j] = temp[i][j];
                    k++;
                }
            }
            for (int i = k; i < 4; i++) {
                game->board[i][j] = ' ';
            }
        }
    } else if (dy == 1) {
        for (int j = 0; j < 4; j++) {
            int k = 3;
            for (int i = 3; i >= 0; i--) {
                if (temp[i][j] != ' ') {
                    game->board[k][j] = temp[i][j];
                    k--;
                }
            }
            for (int i = k; i >= 0; i--) {
                game->board[i][j] = ' ';
            }
        }
    } else if (dx == -1) {
        for (int i = 0; i < 4; i++) {
            int k = 0;
            for (int j = 0; j < 4; j++) {
                if (temp[i][j] != ' ') {
                    game->board[i][k] = temp[i][j];
                    k++;
                }
            }
            for (int j = k; j < 4; j++) {
                game->board[i][j] = ' ';
            }
        }
    } else if (dx == 1) {
        for (int i = 0; i < 4; i++) {
            int k = 3;
            for (int j = 3; j >= 0; j--) {
                if (temp[i][j] != ' ') {
                    game->board[i][k] = temp[i][j];
                    k--;
                }
            }
            for (int j = k; j >= 0; j--) {
                game->board[i][j] = ' ';
            }
        }
    }

    bool changed = false;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (game->board[i][j] != temp[i][j]) {
                changed = true;
                if (game->board[i][j] != ' ') {
                    int value = 0;
                    switch (game->board[i][j]) {
                        case 'A': value = 2; break;
                        case 'B': value = 4; break;
                        case 'C': value = 8; break;
                        case 'D': value = 16; break;
                        case 'E': value = 32; break;
                        case 'F': value = 64; break;
                        case 'G': value = 128; break;
                        case 'H': value = 256; break;
                        case 'I': value = 512; break;
                        case 'J': value = 1024; break;
                        case 'K': value = 2048; break;
                    }
                    game->score += value;
                }
            }
        }
    }

    return changed;
}
//bool update(struct game *game, int dy, int dx) {
//    if ((dy != -1 && dy != 0 && dy != 1) || (dx != -1 && dx != 0 && dx != 1)) {
//        return false;
//    }
//
//    // If dy and dx are both 0, no movement happens
//    if (dy == 0 && dx == 0) {
//        return false;
//    }
//
//    char temp[4][4];
//    for (int i = 0; i < 4; i++) {
//        for (int j = 0; j < 4; j++) {
//            temp[i][j] = game->board[i][j];
//        }
//    }
//
//    if (dy == -1) {
//        for (int j = 0; j < 4; j++) {
//            int k = 0;
//            for (int i = 0; i < 4; i++) {
//                if (temp[i][j] != ' ') {
//                    game->board[k][j] = temp[i][j];
//                    k++;
//                }
//            }
//            for (int i = k; i < 4; i++) {
//                game->board[i][j] = ' ';
//            }
//        }
//    } else if (dy == 1) {
//        for (int j = 0; j < 4; j++) {
//            int k = 3;
//            for (int i = 3; i >= 0; i--) {
//                if (temp[i][j] != ' ') {
//                    game->board[k][j] = temp[i][j];
//                    k--;
//                }
//            }
//            for (int i = k; i >= 0; i--) {
//                game->board[i][j] = ' ';
//            }
//        }
//    } else if (dx == -1) {
//        for (int i = 0; i < 4; i++) {
//            int k = 0;
//            for (int j = 0; j < 4; j++) {
//                if (temp[i][j] != ' ') {
//                    game->board[i][k] = temp[i][j];
//                    k++;
//                }
//            }
//            for (int j = k; j < 4; j++) {
//                game->board[i][j] = ' ';
//            }
//        }
//    } else if (dx == 1) {
//        for (int i = 0; i < 4; i++) {
//            int k = 3;
//            for (int j = 3; j >= 0; j--) {
//                if (temp[i][j] != ' ') {
//                    game->board[i][k] = temp[i][j];
//                    k--;
//                }
//            }
//            for (int j = k; j >= 0; j--) {
//                game->board[i][j] = ' ';
//            }
//        }
//    }
//
//    bool changed = false;
//    game->score = 0;
//    for (int i = 0; i < 4; i++) {
//        for (int j = 0; j < 4; j++) {
//            if (game->board[i][j] != ' ') {
//                int value = 0;
//                switch (game->board[i][j]) {
//                    case 'A': value = 2; break;
//                    case 'B': value = 4; break;
//                    case 'C': value = 8; break;
//                    case 'D': value = 16; break;
//                    case 'E': value = 32; break;
//                    case 'F': value = 64; break;
//                    case 'G': value = 128; break;
//                    case 'H': value = 256; break;
//                    case 'I': value = 512; break;
//                    case 'J': value = 1024; break;
//                    case 'K': value = 2048; break;
//                }
//                game->score += value;
//                changed = true;
//            }
//        }
//    }
//
//    return changed;
//}