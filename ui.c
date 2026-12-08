#include <stdio.h>

// Меню игры
void print_menu() {
    printf("\n=== ИГРА WORDLE ===\n");
    printf("1. Начать игру\n");
    printf("2. Посмотреть статистику\n");
    printf("3. Выход\n");
    printf("Выберите пункт: ");
}

// Отрисовка попытки с цветами
// guess - введенное слово (строка)
// status - массив из 5 чисел (0 - нет, 1 - есть, 2 - на месте)
void print_grid(char *guess, int *status) {
    for (int i = 0; i < 5; i++) {
        // Берем букву из строки (русские буквы занимают 2 байта)
        char b1 = guess[i * 2];
        char b2 = guess[i * 2 + 1];

        // ANSI-цвета: 42 - зеленый фон, 43 - желтый, 0 - сброс
        if (status[i] == 2) {
            printf("\033[42m%c%c\033[0m ", b1, b2); // На своем месте
        } else if (status[i] == 1) {
            printf("\033[43m%c%c\033[0m ", b1, b2); // Есть в слове
        } else {
            printf("%c%c ", b1, b2); // Нет в слове
        }
    }
    printf("\n");
}