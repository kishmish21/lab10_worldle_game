#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "wordle.h"

int main() {
    srand(time(NULL));
    struct Wordle g;
    int choice;

    g.wins = 0;
    g.streak = 0;
    load_stats(&g);

    do {
        print_menu();
        scanf("%d", &choice);
        while (getchar() != '\n');

        if (choice == 1) {
            if (!init_game(&g)) continue;

            char guess[64];
            int win = 0;

            for (int step = 1; step <= 6; step++) {
                printf("\nПопытка %d/6: ", step);
                scanf("%63s", guess);

                if (!is_valid(guess)) {
                    printf("Ошибка: нужно слово из 5 маленьких русских букв!\n");
                    step--;
                    continue;
                }

                win = check_word(&g, guess);
                print_grid(&g, guess);

                if (win) {
                    printf("Ура! Вы угадали слово!\n");
                    break;
                }
            }

            if (!win) {
                printf("Вы проиграли! Было загадано слово: %s\n", g.secret);
            }

            update_stats(&g, win);

        } else if (choice == 2) {
            printf("\n--- СТАТИСТИКА ---\n");
            printf("Побед всего: %d\n", g.wins);
            printf("Текущая серия: %d\n", g.streak);
            printf("------------------\n");
        }

    } while (choice != 3);

    printf("До свидания!\n");
    return 0;
}