#include <stdio.h>

// Чтение рекордов из файла. Если файла нет, ставим нули.
void load_stats(int *wins, int *streak) {
    FILE *f = fopen("scores.txt", "r");
    if (f == NULL) {
        *wins = 0;
        *streak = 0;
        return;
    }
    fscanf(f, "%d %d", wins, streak);
    fclose(f);
}

// Сохранение рекордов в файл
void save_stats(int wins, int streak) {
    FILE *f = fopen("scores.txt", "w");
    if (f != NULL) {
        fprintf(f, "%d %d\n", wins, streak);
        fclose(f);
    }
}

// Функция обновления статистики (вызывается в конце игры)
// is_win = 1 если победа, 0 если поражение
void update_stats(int is_win, int *wins, int *streak) {
    if (is_win) {
        (*wins)++;
        (*streak)++;
    } else {
        *streak = 0; // Серия прерывается при проигрыше
    }
    save_stats(*wins, *streak);
}