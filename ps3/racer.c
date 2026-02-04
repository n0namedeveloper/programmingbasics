#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int n;
    double t;
    scanf("%d %lf", &n, &t);

    // Массивы для хранения дистанции и показаний тахометра.
    int s[1000];
    int v[1000];

    // Чтение данных о каждой части поездки.
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &s[i], &v[i]);
    }

    double left = -1e9; // Минимально возможная скорость.
    double right = 1e9; // Максимально возможная скорость.
    double k = 0; // Значение константы k.

    // Бинарный поиск значения k.
    while (right - left > 1e-7) {
        k = (left + right) / 2;
        double sum_time = 0;

        // Вычисляем суммарное время с текущим k.
        for (int i = 0; i < n; i++) {
            if (v[i] + k <= 0) { // Если скорость отрицательная или нулевая, это невозможно.
                sum_time = INFINITY; // Устанавливаем время в бесконечность, чтобы исключить такое k.
                break;
            }
            sum_time += s[i] / (v[i] + k);
        }

        // Корректируем интервал поиска.
        if (sum_time > t) {
            left = k;
        } else {
            right = k;
        }
    }

    // Выводим значение k с точностью до 6 знаков после запятой.
    printf("%.6f\n", k);

    return 0;
}