#include "game.h"

#include <wchar.h>

/* Оценка догадки. Два прохода — единственный способ правильно обработать
   повторяющиеся буквы. Наивный однопроходный алгоритм красит лишние буквы
   в PRESENT: на АББЕЙ / БОББЙ он подсветит вторую Б как «есть», хотя в
   загаданном слове она уже израсходована на позицию 2. */
void game_score(const Word *secret, const Word *guess, LetterState *out) {
    int used[WORD_LEN] = {0};   /* позиции secret, уже отданные под CORRECT */

    /* Проход 1: точные попадания. */
    for (int i = 0; i < WORD_LEN; i++) {
        if (guess->letters[i] == secret->letters[i]) {
            out[i]  = LETTER_CORRECT;
            used[i] = 1;
        } else {
            out[i]  = LETTER_ABSENT;
        }
    }

    /* Проход 2: буква есть в остатке — с расходом.
       used[j] гарантирует, что одна буква не засчитается дважды. */
    for (int i = 0; i < WORD_LEN; i++) {
        if (out[i] == LETTER_CORRECT) continue;

        for (int j = 0; j < WORD_LEN; j++) {
            if (!used[j] && secret->letters[j] == guess->letters[i]) {
                out[i]  = LETTER_PRESENT;
                used[j] = 1;    /* израсходовали эту букву */
                break;
            }
        }
    }
}

void game_init(Game *g, const Word *secret) {
    wmemcpy(g->secret.letters, secret->letters, WORD_LEN + 1);
    g->secret.len = secret->len;
    g->count = 0;
    g->won   = 0;

    for (int i = 0; i < MAX_TRIES; i++) {
        g->tries[i].guess.len = 0;
        for (int k = 0; k < WORD_LEN; k++) {
            g->tries[i].guess.letters[k] = L'\0';
            g->tries[i].states[k]        = LETTER_ABSENT;
        }
    }
}

int game_submit(Game *g, const Word *guess) {
    if (game_is_over(g)) return 0;

    Guess *t = &g->tries[g->count];

    wmemcpy(t->guess.letters, guess->letters, WORD_LEN + 1);
    t->guess.len = guess->len;

    game_score(&g->secret, &t->guess, t->states);

    /* Победа — если все буквы на своих местах. */
    int all_correct = 1;
    for (int i = 0; i < WORD_LEN; i++) {
        if (t->states[i] != LETTER_CORRECT) { all_correct = 0; break; }
    }
    if (all_correct) g->won = 1;

    g->count++;
    return 1;
}

int game_is_won(const Game *g)  { return g->won; }

int game_is_over(const Game *g) { return g->won || g->count >= MAX_TRIES; }
