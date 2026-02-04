#include <stdio.h>
#include <stdlib.h>

int sumDigits(int num) {
    int sum = 0;
    while (num > 0) {
        sum += num % 10; // Добавляем последнюю цифру числа к сумме.
        num /= 10;       // Удаляем последнюю цифру из числа.
    }
    return sum;
}

int main() {
    // Предполагаем, что входное число не будет длиннее 1000000 цифр.
    char num[1000000];
    scanf("%s", num); // Считываем число как строку.

    int result = 0;
    // Находим сумму всех цифр в числе.
    for (int i = 0; num[i] != '\0'; i++) {
        result += num[i] - '0'; // Преобразуем символ цифры в соответствующее число.
    }

    // Повторяем процесс, пока не получим однозначное число.
    while (result > 9) {
        result = sumDigits(result);
    }

    printf("%d\n", result); // Выводим результат.

    return 0;
}
