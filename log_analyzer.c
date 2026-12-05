// log_analyzer.c — модуль 3
// считает ошибки по часам и минутам, находит топ-5

#include "log_analyzer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int by_hour(LogEntry *arr, int n, Bucket *b) {
    // инициализируем все 24 часа нулями
    for (int h = 0; h < 24; h++) {
        b[h].key = h;
        b[h].total = 0;
        b[h].info = 0;
        b[h].warn = 0;
        b[h].error = 0;
    }

    // считаем
    for (int i = 0; i < n; i++) {
        int h = arr[i].hour;
        if (h < 0 || h > 23) continue;
        b[h].total++;

        if (strcmp(arr[i].level, "INFO") == 0)
            b[h].info++;
        else if (strcmp(arr[i].level, "WARNING") == 0)
            b[h].warn++;
        else if (strcmp(arr[i].level, "ERROR") == 0 || strcmp(arr[i].level, "CRITICAL") == 0)
            b[h].error++;
    }

    return 24;
}

int by_minute(LogEntry *arr, int n, Bucket *b) {
    // инициализируем 60 минут
    for (int m = 0; m < 60; m++) {
        b[m].key = m;
        b[m].total = 0;
        b[m].info = 0;
        b[m].warn = 0;
        b[m].error = 0;
    }

    for (int i = 0; i < n; i++) {
        int m = arr[i].minute;
        if (m < 0 || m > 59) continue;
        b[m].total++;

        if (strcmp(arr[i].level, "INFO") == 0)
            b[m].info++;
        else if (strcmp(arr[i].level, "WARNING") == 0)
            b[m].warn++;
        else if (strcmp(arr[i].level, "ERROR") == 0 || strcmp(arr[i].level, "CRITICAL") == 0)
            b[m].error++;
    }

    return 60;
}

// сравнение для qsort — больше count = раньше
int cmp_err(const void *a, const void *b) {
    ErrMsg *ea = (ErrMsg *)a;
    ErrMsg *eb = (ErrMsg *)b;
    return eb->count - ea->count;
}

int top5_errors(LogEntry *arr, int n, ErrMsg *top, int max_top) {
    // сначала собираем все уникальные сообщения
    ErrMsg all[MAX_ERR_MSG];
    int uniq = 0;

    for (int i = 0; i < n; i++) {
        // только ERROR и CRITICAL
        if (strcmp(arr[i].level, "ERROR") != 0 && strcmp(arr[i].level, "CRITICAL") != 0)
            continue;

        // ищем, есть ли уже такое сообщение
        int found = 0;
        for (int j = 0; j < uniq; j++) {
            if (strcmp(all[j].text, arr[i].text) == 0) {
                all[j].count++;
                found = 1;
                break;
            }
        }

        if (found == 0 && uniq < MAX_ERR_MSG) {
            strcpy(all[uniq].text, arr[i].text);
            all[uniq].count = 1;
            uniq++;
        }
    }

    // сортируем по убыванию count
    qsort(all, uniq, sizeof(ErrMsg), cmp_err);

    // берём топ
    int k = uniq < max_top ? uniq : max_top;
    for (int i = 0; i < k; i++) {
        top[i] = all[i];
    }

    return k;
}
