#ifndef STATS_H
#define STATS_H

typedef struct {
    int played;         /* всего сыграно игр */
    int wins;           /* всего побед */
    int current_streak; /* текущая серия побед */
    int max_streak;     /* максимальная серия побед */
} Stats;

/* Загружает статистику из файла. Если файла нет — обнуляет поля. */
void stats_load(Stats *s, const char *path);

/* Сохраняет статистику в файл. Возвращает 0 при успехе, -1 при ошибке. */
int stats_save(const Stats *s, const char *path);

/* Обновляет статистику по итогам партии (won: 1 — победа, 0 — поражение). */
void stats_update(Stats *s, int won);

#endif
