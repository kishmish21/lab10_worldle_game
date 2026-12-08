#include <stdio.h>

void print_menu() {
    printf("\n=== ИГРА WORDLE ===\n");
    printf("1. Начать игру\n");
    printf("2. Посмотреть статистику\n");
    printf("3. Выход\n");
    printf("Выберите пункт: ");
}

void print_grid(char *guess, int *status) {
    for (int i = 0; i < 5; i++) {
        char b1 = guess[i * 2];
        char b2 = guess[i * 2 + 1];
        if (status[i] == 2) {
            printf("\033[42m%c%c\033[0m ", b1, b2);
        } else if (status[i] == 1) {
            printf("\033[43m%c%c\033[0m ", b1, b2); 
        } else {
            printf("%c%c ", b1, b2);
    }
    printf("\n");
}