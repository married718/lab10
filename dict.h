#ifndef DICT_H
#define DICT_H

#include "wordle.h"

#define DICT_MAX 4096

typedef struct {
    Word words[DICT_MAX];   /* загруженные слова              */
    int  count;             /* сколько загружено              */
    int  skipped;           /* сколько строк отброшено        */
} Dict;

/* Читает файл построчно. Возвращает число слов, -1 — файл не открылся. */
int dict_load(Dict *d, const char *path);

/* Индекс случайного слова, -1 если словарь пуст. */
int dict_pick(const Dict *d);

/* 1, если слово есть в словаре (регистр не важен), иначе 0. */
int dict_contains(const Dict *d, const wchar_t *w);

/* Приводит строку к нижнему регистру на месте (латиница и кириллица). */
void word_to_lower(wchar_t *s);

#endif
