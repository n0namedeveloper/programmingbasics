#include <stdlib.h>
#include <stdbool.h>
#include "stdio.h"
#include "k.h"
#include <ncurses.h>
#include "hof.h"
#include "ui.h"

int main(){

    struct game game;
    struct player list[10];
    int size = 0;

    // Загрузка списка лучших игроков
    load(list);

    // Инициализация игры
    init_game(&game);

    // Инициализация ncurses
    initscr();

    // Главный игровой цикл
    while (1) {
        // Обновляем экран
        render(game);

        // Если игра выиграна, завершаем цикл
        if (is_game_won(game)) {
            printf("Game won!\n");
            break;
        }

        // Если невозможно сделать ход, завершаем игру
        if (!is_move_possible(game)) {
            printf("Game over!\n");
            break;
        }

        // Добавляем случайный элемент
        add_random_tile(&game);

        // Получаем направление от игрока
        int dy, dx;
        scanf("%d %d", &dy, &dx);

        // Обновляем игровое поле
        if (!update(&game, dy, dx)) {
            printf("Invalid move!\n");
        }
    }

    // Когда игра закончена, добавляем игрока в список лучших игроков
    struct player player = { .name = "PlayerName", .score = game.score }; // имя игрока может быть получено другим способом
    add_player(list, &size, player);

    // Сохраняем список лучших игроков
    save(list, size);

    // Завершаем работу с ncurses
    endwin();
    return 0;
}
