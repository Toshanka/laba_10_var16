// log_report.c — модуль 4
// рисует столбики и сохраняет summary.txt

#include "log_report.h"
#include <stdio.h>
#include <string.h>

void draw_hourly(Bucket *b, int cnt) {
    int mx = 0;
    for (int i = 0; i < cnt; i++) {
        if (b[i].total > mx) mx = b[i].total;
    }

    printf("\n");
    printf("%-4s  %-6s  %-6s  %-6s  %-6s  %s\n", "час", "INFO", "WARN", "ERROR", "всего", "столбец");
    printf("--------------------------------------------------------\n");

    if (mx == 0) {
        printf("Нет данных для отображения.\n");
        return;
    }

    for (int i = 0; i < cnt; i++) {
        if (b[i].total == 0) continue;

        int blen = (b[i].total * MAX_BAR) / mx;
        if (b[i].total > 0 && blen == 0) blen = 1;

        printf("%-4d  %-6d  %-6d  %-6d  %-6d  ", b[i].key, b[i].info, b[i].warn, b[i].error, b[i].total);

        for (int j = 0; j < blen; j++) {
            printf("\xe2\x96\x88");
        }
        printf("\n");
    }
}

void draw_minute(Bucket *b, int cnt) {
    int mx = 0;
    for (int i = 0; i < cnt; i++) {
        if (b[i].total > mx) mx = b[i].total;
    }

    printf("\n");
    printf("%-4s  %-8s  %s\n", "мин", "всего", "столбец");
    printf("--------------------------------\n");

    if (mx == 0) {
        printf("Нет данных для отображения.\n");
        return;
    }

    for (int i = 0; i < cnt; i++) {
        if (b[i].total == 0) continue;

        int blen = (b[i].total * MAX_BAR) / mx;
        if (b[i].total > 0 && blen == 0) blen = 1;

        printf("%-4d  %-8d  ", b[i].key, b[i].total);

        for (int j = 0; j < blen; j++) {
            printf("\xe2\x96\x88");
        }
        printf("\n");
    }
}

void save_summary(char *fname, Bucket *hb, int hc, Bucket *mb, int mc, ErrMsg *top, int t5n) {
    FILE *f = fopen(fname, "w");
    if (f == NULL) {
        printf("Ошибка: не удалось создать %s\n", fname);
        return;
    }

    fprintf(f, "=== Сводка журнала ===\n\n");

    fprintf(f, "Таблица по часам:\n");
    fprintf(f, "%-4s  %-8s  %-8s  %-8s  %-8s  %s\n", "час", "INFO", "WARN", "ERROR", "всего", "столбец");
    fprintf(f, "------------------------------------------------------------\n");

    int mx = 0;
    for (int i = 0; i < hc; i++) {
        if (hb[i].total > mx) mx = hb[i].total;
    }

    for (int i = 0; i < hc; i++) {
        if (hb[i].total == 0) continue;

        fprintf(f, "%-4d  %-8d  %-8d  %-8d  %-8d  ", hb[i].key, hb[i].info, hb[i].warn, hb[i].error, hb[i].total);

        int blen = mx > 0 ? (hb[i].total * MAX_BAR) / mx : 0;
        if (hb[i].total > 0 && blen == 0) blen = 1;

        for (int j = 0; j < blen; j++) {
            fprintf(f, "\xe2\x96\x88");
        }
        fprintf(f, "\n");
    }

    fprintf(f, "\nТаблица по минутам:\n");
    fprintf(f, "%-4s  %-8s  %s\n", "мин", "всего", "столбец");
    fprintf(f, "--------------------------------\n");

    int mx2 = 0;
    for (int i = 0; i < mc; i++) {
        if (mb[i].total > mx2) mx2 = mb[i].total;
    }

    for (int i = 0; i < mc; i++) {
        if (mb[i].total == 0) continue;

        fprintf(f, "%-4d  %-8d  ", mb[i].key, mb[i].total);

        int blen = mx2 > 0 ? (mb[i].total * MAX_BAR) / mx2 : 0;
        if (mb[i].total > 0 && blen == 0) blen = 1;

        for (int j = 0; j < blen; j++) {
            fprintf(f, "\xe2\x96\x88");
        }
        fprintf(f, "\n");
    }

    fprintf(f, "\nТоп-5 самых частых сбоев:\n");
    if (t5n == 0) {
        fprintf(f, "  Сбоев (ERROR/CRITICAL) не обнаружено.\n");
    } else {
        for (int i = 0; i < t5n; i++) {
            fprintf(f, "  %d. %s — %d раз(а)\n", i + 1, top[i].text, top[i].count);
        }
    }

    int pk = 0;
    for (int i = 1; i < hc; i++) {
        if (hb[i].total > hb[pk].total) pk = i;
    }

    if (hb[pk].total > 0) {
        fprintf(f, "\nпик %d часов\n", hb[pk].key);
    } else {
        fprintf(f, "\nпик: нет записей\n");
    }

    if (t5n > 0) {
        fprintf(f, "частый сбой: %s\n", top[0].text);
    }

    fclose(f);
    printf("Сводка сохранена в %s\n", fname);
}

int peak_hour(Bucket *b, int cnt) {
    int pk = 0;
    for (int i = 1; i < cnt; i++) {
        if (b[i].total > b[pk].total) pk = i;
    }
    return b[pk].key;
}
