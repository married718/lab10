#ifndef WORDLE_H
#define WORDLE_H

#include <wchar.h>

#define WORD_LEN   5
#define MAX_TRIES  6

typedef enum {
    LETTER_ABSENT  = 0,
    LETTER_PRESENT = 1,
    LETTER_CORRECT = 2
} LetterState;

typedef struct {
    wchar_t letters[WORD_LEN + 1];
    int     len;
} Word;

typedef struct {
    Word        guess;
    LetterState states[WORD_LEN];
} Guess;

typedef struct {
    Word  secret;
    Guess tries[MAX_TRIES];
    int   count;
    int   won;
} Game;

#endif
