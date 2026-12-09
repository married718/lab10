#ifndef UI_H
#define UI_H

#include "wordle.h"
#include "stats.h"

/* Рисует сетку попыток (MAX_TRIES x WORD_LEN) с раскраской букв. */
void ui_draw_board(const Game *g);

/* Рисует русскую клавиатуру с актуальными статусами использованных букв. */
void ui_draw_keyboard(const Game *g);

/* Выводит легенду цветов. */
void ui_draw_legend(void);

/* Выводит итоговую статистику игр и серий. */
void ui_draw_stats(const Stats *s);

#endif
