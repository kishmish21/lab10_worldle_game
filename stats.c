#include <stdio.h>
#include "wordle.h"

void load_stats(struct Wordle *g) {
    FILE *f = fopen("scores.txt", "r");
    if (f == NULL) {
        g->wins = 0;
        g->streak = 0;
        return;
    }
    fscanf(f, "%d %d", &g->wins, &g->streak);
    fclose(f);
}

void save_stats(struct Wordle *g) {
    FILE *f = fopen("scores.txt", "w");
    if (f != NULL) {
        fprintf(f, "%d %d\n", g->wins, g->streak);
        fclose(f);
    }
}

void update_stats(struct Wordle *g, int is_win) {
    if (is_win) {
        g->wins++;
        g->streak++;
    } else {
        g->streak = 0;
    }
    save_stats(g);
}