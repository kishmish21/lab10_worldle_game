#include <string.h>
#include "wordle.h"

int check_word(struct Wordle *g, char *guess) {
    int used[5] = {0};
    int win = 1;

    for (int i = 0; i < 5; i++) {
        if (strncmp(&guess[i * 2], &g->secret[i * 2], 2) == 0) {
            g->status[i] = 2;
            used[i] = 1;
        } else {
            g->status[i] = 0;
            win = 0;
        }
    }

    for (int i = 0; i < 5; i++) {
        if (g->status[i] == 2) continue;

        for (int j = 0; j < 5; j++) {
            if (!used[j] && strncmp(&guess[i * 2], &g->secret[j * 2], 2) == 0) {
                g->status[i] = 1;
                used[j] = 1;
                break;
            }
        }
    }

    return win;
}