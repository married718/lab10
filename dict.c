#include "dict.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <wctype.h>

#define LINE_MAX_LEN 128   /* буфер на строку файла: 5 русских букв = 5 wchar_t + \n */

void word_to_lower(wchar_t *s) {
    for (int i = 0; s[i] != L'\0'; i++) {
        s[i] = towlower(s[i]);          /* широкий аналог tolower, работает с кириллицей */
    }
}

/* Разбирает широкую строку в Word.
   Возвращает 0 при успехе, -1 если строка не годится в слово. */
static int word_from_wstr(Word *w, const wchar_t *s) {
    int n = (int)wcslen(s);

    if (n != WORD_LEN) return -1;              /* не та длина */

    for (int i = 0; i < n; i++) {
        if (!iswalpha(s[i])) return -1;        /* цифра, пробел, знак препинания */
        w->letters[i] = towlower(s[i]);        /* сразу нормализуем регистр */
    }

    w->letters[n] = L'\0';
    w->len = n;
    return 0;
}

int dict_load(Dict *d, const char *path) {
    d->count   = 0;
    d->skipped = 0;

    FILE *f = fopen(path, "r");
    if (f == NULL) return -1;                  /* файла нет или нет прав */

    wchar_t line[LINE_MAX_LEN];
    int first = 1;

    while (fgetws(line, LINE_MAX_LEN, f) != NULL) {
        /* 1. срезать перевод строки: \n (Unix) и \r (Windows) */
        line[wcscspn(line, L"\r\n")] = L'\0';

        /* 2. срезать BOM в самом начале файла */
        if (first) {
            if (line[0] == 0xFEFF) {
                memmove(line, line + 1,
                        (wcslen(line + 1) + 1) * sizeof(wchar_t));
            }
            first = 0;
        }

        /* 3. пустая строка — не ошибка, просто считаем и идём дальше */
        if (line[0] == L'\0') { d->skipped++; continue; }

        /* 4. разобрать; не подошло — отбросить, не падать */
        Word w;
        if (word_from_wstr(&w, line) != 0) { d->skipped++; continue; }

        if (d->count >= DICT_MAX) break;       /* защита от переполнения */
        d->words[d->count++] = w;
    }

    fclose(f);
    return d->count;
}

int dict_pick(const Dict *d) {
    if (d->count <= 0) return -1;              /* пустой словарь — не падаем */
    return rand() % d->count;
}

int dict_contains(const Dict *d, const wchar_t *w) {
    wchar_t buf[WORD_LEN + 1];
    int i = 0;

    /* копия в нижнем регистре: вводимое слово приходит как есть */
    while (i < WORD_LEN && w[i] != L'\0') {
        buf[i] = towlower(w[i]);
        i++;
    }
    buf[i] = L'\0';

    if (i != WORD_LEN) return 0;               /* не 5 букв — сразу нет */

    for (int k = 0; k < d->count; k++) {
        if (wcscmp(d->words[k].letters, buf) == 0) return 1;
    }
    return 0;
}
