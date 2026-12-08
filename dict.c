#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "wordle.h"

int is_valid(char *w) {
    if (strlen(w) != 10) return 0;

    unsigned char *u = (unsigned char *)w;
    for (int i = 0; i < 10; i += 2) {
        int is_a_p = (u[i] == 0xD0 && u[i + 1] >= 0x80 && u[i + 1] <= 0xBF);
        int is_r_ya = (u[i] == 0xD1 && u[i + 1] >= 0x80 && u[i + 1] <= 0x8F);
        int is_yo = (u[i] == 0xD0 && u[i + 1] == 0x91);

        if (!is_a_p && !is_r_ya && !is_yo) return 0;
    }
    return 1;
}

int init_game(struct Wordle *g) {
    FILE *f = fopen("words.txt", "r");
    if (f == NULL) {
        printf("Ошибка: нет файла words.txt!\n");
        return 0;
    }

    g->count = 0;
    char buf[64];

    while (fscanf(f, "%63s", buf) == 1) {
        int len = strlen(buf);
        // Убираем символы переноса строки, если они есть
        while (len > 0 && (buf[len - 1] == '\r' || buf[len - 1] == '\n')) {
            buf[len - 1] = '\0';
            len--;
        }

        // Проверяем, что слово валидное и длина ровно 10 байт (5 русских букв)
        if (len == 10 && is_valid(buf) && g->count < 100) {
            strncpy(g->dict[g->count], buf, 10);
            g->dict[g->count][10] = '\0';
            g->count++;
        }
    }
    fclose(f);

    if (g->count == 0) {
        printf("Ошибка: файл пуст или нет русских слов из 5 букв!\n");
        return 0;
    }

    int random_index = rand() % g->count;
    strncpy(g->secret, g->dict[random_index], 10);
    g->secret[10] = '\0';
    
    return 1;
}