#ifndef WORDLE_H
#define WORDLE_H

struct Wordle {
    char dict[100][11];
    int count;
    char secret[11];
    int status[5];
    int wins;
    int streak;
};

int init_game(struct Wordle *g);
int is_valid(char *word);
int check_word(struct Wordle *g, char *guess);

void load_stats(struct Wordle *g);
void save_stats(struct Wordle *g);
void update_stats(struct Wordle *g, int is_win);

void print_menu();
void print_grid(struct Wordle *g, char *guess);

#endif