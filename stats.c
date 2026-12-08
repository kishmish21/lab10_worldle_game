#include <stdio.h>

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

void save_stats(int wins, int streak) {
    FILE *f = fopen("scores.txt", "w");
    if (f != NULL) {
        fprintf(f, "%d %d\n", wins, streak);
        fclose(f);
    }
}

void update_stats(int is_win, int *wins, int *streak) {
    if (is_win) {
        (*wins)++;
        (*streak)++;
    } else {
        *streak = 0; 
    }
    save_stats(*wins, *streak);
}