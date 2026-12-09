#include "ui.h"
#include <wchar.h>

#define COLOR_RESET   L"\033[0m"
#define COLOR_GREEN   L"\033[42;30m"  /* на своём месте */
#define COLOR_YELLOW  L"\033[43;30m"  /* есть в слове */
#define COLOR_GRAY    L"\033[100;37m" /* нет в слове */
#define COLOR_EMPTY   L"\033[47;30m"  /* не использована */

static void print_colored_letter(wchar_t ch, LetterState state, int used) {
    if (!used) {
        wprintf(L"%ls %lc %ls ", COLOR_EMPTY, ch, COLOR_RESET);
        return;
    }

    switch (state) {
        case LETTER_CORRECT:
            wprintf(L"%ls %lc %ls ", COLOR_GREEN, ch, COLOR_RESET);
            break;
        case LETTER_PRESENT:
            wprintf(L"%ls %lc %ls ", COLOR_YELLOW, ch, COLOR_RESET);
            break;
        case LETTER_ABSENT:
        default:
            wprintf(L"%ls %lc %ls ", COLOR_GRAY, ch, COLOR_RESET);
            break;
    }
}

void ui_draw_board(const Game *g) {
    if (!g) return;

    wprintf(L"\n=== СЕТКА ПОПЫТОК ===\n");
    for (int i = 0; i < MAX_TRIES; i++) {
        if (i < g->count) {
            for (int j = 0; j < WORD_LEN; j++) {
                print_colored_letter(g->tries[i].guess.letters[j],
                                     g->tries[i].states[j], 1);
            }
        } else {
            for (int j = 0; j < WORD_LEN; j++) {
                wprintf(L"[ _ ] ");
            }
        }
        wprintf(L"\n");
    }
}

void ui_draw_keyboard(const Game *g) {
    if (!g) return;

    const wchar_t *rows[] = {
        L"йцукенгшщзхъ",
        L"фывапролджэ",
        L"ячсмитьбю"
    };

    wprintf(L"\n=== КЛАВИАТУРА ===\n");
    for (int r = 0; r < 3; r++) {
        for (int k = 0; rows[r][k] != L'\0'; k++) {
            wchar_t key = rows[r][k];
            LetterState best = LETTER_ABSENT;
            int found = 0;

            for (int t = 0; t < g->count; t++) {
                for (int c = 0; c < WORD_LEN; c++) {
                    if (g->tries[t].guess.letters[c] == key) {
                        if (!found || g->tries[t].states[c] > best) {
                            best = g->tries[t].states[c];
                        }
                        found = 1;
                    }
                }
            }
            print_colored_letter(key, best, found);
        }
        wprintf(L"\n\n");
    }
}

void ui_draw_legend(void) {
    wprintf(L"%ls   %ls на своём месте   %ls   %ls есть в слове   %ls   %ls нет\n",
            COLOR_GREEN, COLOR_RESET,
            COLOR_YELLOW, COLOR_RESET,
            COLOR_GRAY, COLOR_RESET);
}

void ui_draw_stats(const Stats *s) {
    if (!s) return;

    wprintf(L"\n--- СТАТИСТИКА ---\n");
    wprintf(L"Игр: %d | Побед: %d | Текущая серия: %d | Рекорд серии: %d\n",
            s->played, s->wins, s->current_streak, s->max_streak);
}
