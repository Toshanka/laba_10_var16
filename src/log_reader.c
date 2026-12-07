// log_reader.c — модуль 1
// читает server_log.txt построчно, парсит дату, время, уровень, текст
// битые строки пропускает

#include "log_reader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// проверка даты YYYY-MM-DD
int is_date(char *s) {
    int len = (int)strlen(s);
    if (len != 10) return 0;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (s[i] != '-') return 0;
        } else {
            if (isdigit((unsigned char)s[i]) == 0) return 0;
        }
    }
    int month = (s[5] - '0') * 10 + (s[6] - '0');
    int day = (s[8] - '0') * 10 + (s[9] - '0');
    if (month < 1 || month > 12 || day < 1 || day > 31) return 0;
    return 1;
}

// проверка времени HH:MM:SS
int is_time(char *s) {
    int len = (int)strlen(s);
    if (len != 8) return 0;
    for (int i = 0; i < 8; i++) {
        if (i == 2 || i == 5) {
            if (s[i] != ':') return 0;
        } else {
            if (isdigit((unsigned char)s[i]) == 0) return 0;
        }
    }
    int h = (s[0] - '0') * 10 + (s[1] - '0');
    int m = (s[3] - '0') * 10 + (s[4] - '0');
    int sec = (s[6] - '0') * 10 + (s[7] - '0');
    if (h > 23 || m > 59 || sec > 59) return 0;
    return 1;
}

// проверка уровня — только заглавные буквы
int is_level(char *s) {
    if (s[0] == '\0') return 0;
    for (int i = 0; s[i] != '\0'; i++) {
        if (isupper((unsigned char)s[i]) == 0) return 0;
    }
    return 1;
}

int read_log(char *fname, LogEntry *arr, int max_n) {
    FILE *f = fopen(fname, "r");
    if (f == NULL) {
        printf("Ошибка: не удалось открыть файл %s\n", fname);
        return -1;
    }

    char line[MAX_LINE];
    int n = 0;
    int num = 0;

    while (fgets(line, MAX_LINE, f) != NULL) {
        num++;

        // пропускаем пустые строки
        if (line[0] == '\n' || line[0] == '\r' || line[0] == '\0') continue;

        char d[16], t[16], lv[32];
        int pos = 0;

        // парсим строку
        int cnt = sscanf(line, "%10s %8s %31s%n", d, t, lv, &pos);

        // если не удалось распарсить, уровень слишком длинный или битые данные — пропускаем
        if (cnt != 3 ||
            (line[pos] != ' ' && line[pos] != '\t' && line[pos] != '\n' && line[pos] != '\r' && line[pos] != '\0') ||
            is_date(d) == 0 || is_time(t) == 0 || is_level(lv) == 0) {
            printf("строка %d — битая, пропускаем\n", num);
            continue;
        }

        // достигли максимума
        if (n >= max_n) {
            printf("достигнут максимум записей\n");
            break;
        }

        // заполняем структуру
        arr[n].hour = (t[0] - '0') * 10 + (t[1] - '0');
        arr[n].minute = (t[3] - '0') * 10 + (t[4] - '0');
        strcpy(arr[n].date, d);
        strcpy(arr[n].time_str, t);
        strcpy(arr[n].level, lv);

        // берём текст после уровня
        char *txt = line + pos;
        // убираем пробелы в начале
        while (*txt == ' ' || *txt == '\t') txt++;

        // убираем \r\n и пробелы в конце
        int len = (int)strlen(txt);
        while (len > 0 && (txt[len - 1] == '\n' || txt[len - 1] == '\r' || txt[len - 1] == ' ' || txt[len - 1] == '\t')) {
            len--;
            txt[len] = '\0';
        }

        strncpy(arr[n].text, txt, MAX_STR - 1);
        arr[n].text[MAX_STR - 1] = '\0';
        n++;
    }

    fclose(f);
    return n;
}
