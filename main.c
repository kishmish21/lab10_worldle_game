#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "wordle.h"

int main() {
    srand(time(NULL));
    struct Wordle g;

    if (!init_game(&g)) return 1;

    char guess[64];
    for (int step = 1; step <= 6; step++) {
        printf("\nПопытка %d/6: ", step);
        scanf("%63s", guess);

        if (!is_valid(guess)) {
            printf("Ошибка: нужно слово из 5 маленьких русских букв!\n");
            step--;
            continue;
        }

        int win = check_word(&g, guess);

        for (int i = 0; i < 5; i++) {
            char b1 = guess[i * 2];
            char b2 = guess[i * 2 + 1];

            if (g.status[i] == 2) printf("[%c%c] ", b1, b2);
            else if (g.status[i] == 1) printf("(%c%c) ", b1, b2);
            else printf(" %c%c  ", b1, b2);
        }
        printf("\n");

        if (win) {
            printf("Угадал!\n");
            return 0;
        }
    }

    printf("Проиграл! Было слово: %s\n", g.secret);
    return 0;
}