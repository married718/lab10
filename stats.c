#include "stats.h"
#include <stdio.h>

void stats_load(Stats *s, const char *path) {
    if (!s) return;

    s->played = 0;
    s->wins = 0;
    s->current_streak = 0;
    s->max_streak = 0;

    if (!path) return;

    FILE *f = fopen(path, "r");
    if (!f) return;

    if (fscanf(f, "%d %d %d %d",
               &s->played, &s->wins,
               &s->current_streak, &s->max_streak) != 4) {
        s->played = 0;
        s->wins = 0;
        s->current_streak = 0;
        s->max_streak = 0;
    }

    fclose(f);
}

int stats_save(const Stats *s, const char *path) {
    if (!s || !path) return -1;

    FILE *f = fopen(path, "w");
    if (!f) return -1;

    fprintf(f, "%d %d %d %d\n",
            s->played, s->wins,
            s->current_streak, s->max_streak);

    fclose(f);
    return 0;
}

void stats_update(Stats *s, int won) {
    if (!s) return;

    s->played++;
    if (won) {
        s->wins++;
        s->current_streak++;
        if (s->current_streak > s->max_streak) {
            s->max_streak = s->current_streak;
        }
    } else {
        s->current_streak = 0;
    }
}
