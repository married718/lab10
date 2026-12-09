#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <wchar.h>
#include <wctype.h>

#include "dict.h"
#include "game.h"
#include "stats.h"
#include "ui.h"
#include "wordle.h"

#define STATS_PATH  "data/scores.txt"
#define LINE_CAP    64

/* Читает строку из stdin, убирает \n и \r, приводит к нижнему регистру.
   Возвращает длину строки (>=0) или -1 при EOF. */
static int read_line(wchar_t *buf, int cap) {
    if (fgetws(buf, cap, stdin) == NULL) return -1;

    /* режем всё после первого \r или \n (включая сам) */
    buf[wcscspn(buf, L"\r\n")] = L'\0';

    /* дополнительно срезаем хвостовые пробелы и табуляции */
    size_t n = wcslen(buf);
    while (n > 0 && (buf[n - 1] == L' ' || buf[n - 1] == L'\t')) {
        buf[--n] = L'\0';
    }

    word_to_lower(buf);
    return (int)n;
}

/* Собирает Word из строки длиной ровно WORD_LEN. */
static int to_word(const wchar_t *s, Word *w) {
    if ((int)wcslen(s) != WORD_LEN) return -1;
    wmemcpy(w->letters, s, WORD_LEN + 1);
    w->len = WORD_LEN;
    return 0;
}

int main(int argc, char **argv) {
    setlocale(LC_ALL, "");

    const char *dict_path = (argc > 1) ? argv[1] : "data/words_ru.txt";

    Dict d;
    int n = dict_load(&d, dict_path);
    if (n <= 0) {
        wprintf(L"Не удалось загрузить словарь: %hs\n", dict_path);
        return 1;
    }
    wprintf(L"Словарь загружен: %d слов (пропущено %d).\n", n, d.skipped);

    srand((unsigned)time(NULL));

    Stats st;
    stats_load(&st, STATS_PATH);

    int again = 1;
    while (again) {
        int idx = dict_pick(&d);
        if (idx < 0) break;
        const Word *secret = &d.words[idx];

        Game g;
        game_init(&g, secret);

        while (!game_is_over(&g)) {
            ui_draw_board(&g);
            ui_draw_keyboard(&g);
            ui_draw_legend();
            wprintf(L"\nПопытка %d из %d. Введите слово из %d букв: ",
                    g.count + 1, MAX_TRIES, WORD_LEN);

            wchar_t line[LINE_CAP];
            int len = read_line(line, LINE_CAP);
            if (len < 0) { again = 0; break; }
            if (len != WORD_LEN) {
                wprintf(L"Нужно ровно %d букв.\n", WORD_LEN);
                continue;
            }
            if (!dict_contains(&d, line)) {
                wprintf(L"Такого слова нет в словаре.\n");
                continue;
            }

            Word guess;
            to_word(line, &guess);
            game_submit(&g, &guess);
        }

        if (!again) break;

        ui_draw_board(&g);
        ui_draw_keyboard(&g);

        if (game_is_won(&g)) {
            wprintf(L"\nПобеда! Загаданное слово: ");
        } else {
            wprintf(L"\nПопытки кончились. Загаданное слово: ");
        }
        wprintf(L"%ls\n", g.secret.letters);

        stats_update(&st, game_is_won(&g));

        wprintf(L"\nСыграть ещё? [y/n]: ");
        wchar_t ans[LINE_CAP];
        if (read_line(ans, LINE_CAP) < 0 || ans[0] != L'y') again = 0;
    }

    if (stats_save(&st, STATS_PATH) != 0) {
        wprintf(L"Не удалось сохранить статистику в %hs\n", STATS_PATH);
    }
    ui_draw_stats(&st);

    return 0;
}
