#ifndef WORDLE_H
#define WORDLE_H

struct Wordle {
    char dict[100][11];
    int count;
    char secret[11];
    int status[5];
};

int init_game(struct Wordle *g);
int is_valid(char *word);
int check_word(struct Wordle *g, char *guess);

#endif