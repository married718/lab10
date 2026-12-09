#ifndef GAME_H
#define GAME_H

#include "wordle.h"

/* Начать партию с загаданным словом. Обнуляет попытки. */
void game_init(Game *g, const Word *secret);

/* Принять догадку.
   Возвращает 1, если попытка засчитана, 0 — если партия уже кончилась. */
int game_submit(Game *g, const Word *guess);

int game_is_won(const Game *g);
int game_is_over(const Game *g);

/* Заполняет states по каждой букве догадки.
   Вынесена отдельной функцией — её и проверяют тестом. */
void game_score(const Word *secret, const Word *guess, LetterState *out);

#endif
