// log_filter.c — модуль 2
// фильтрует записи по уровню, времени, ключевому слову

#include "log_filter.h"
#include <string.h>
#include <ctype.h>

// переводим строку в нижний регистр
void to_lower(char *s, char *d) {
    int i = 0;
    while (s[i] != '\0') {
        d[i] = (char)tolower((unsigned char)s[i]);
        i++;
    }
    d[i] = '\0';
}

int filter_entries(LogEntry *src, int n, LogEntry *dst, int max_dst, LogFilter *fl) {
    int out = 0;

    for (int i = 0; i < n && out < max_dst; i++) {
        // фильтр по уровню (без учета регистра)
        if (fl->level[0] != '\0') {
            char lv1[32], lv2[32];
            to_lower(src[i].level, lv1);
            to_lower(fl->level, lv2);
            if (strcmp(lv1, lv2) != 0) continue;
        }

        // фильтр по времени
        if (fl->h_from >= 0 && src[i].hour < fl->h_from) continue;
        if (fl->h_to >= 0 && src[i].hour > fl->h_to) continue;

        // фильтр по ключевому слову
        if (fl->kw[0] != '\0') {
            char tmp1[MAX_STR];
            char tmp2[128];
            to_lower(src[i].text, tmp1);
            to_lower(fl->kw, tmp2);
            if (strstr(tmp1, tmp2) == NULL) continue;
        }

        // запись прошла фильтр
        dst[out] = src[i];
        out++;
    }

    return out;
}
