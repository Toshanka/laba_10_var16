// menu.c — меню программы
// тут всё меню и режимы

#include "menu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// безопасное чтение строки с удалением \r\n
static void read_line(char *buf, int size) {
    if (fgets(buf, size, stdin) != NULL) {
        int len = (int)strlen(buf);
        while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
            buf[--len] = '\0';
        }
    } else {
        buf[0] = '\0';
    }
}

void clrscr(void) {
    system("cls");
}

void pause(void) {
    printf("\nНажмите Enter для продолжения...");
    getchar();
}

int show_menu(void) {
    clrscr();
    printf("====================================\n");
    printf("   Журнал сервера — анализ записей\n");
    printf("====================================\n\n");
    printf("  1. Показать все записи\n");
    printf("  2. Отфильтровать записи\n");
    printf("  3. Анализ: ошибки по часам/минутам\n");
    printf("  4. Отчёт: столбики + summary.txt\n");
    printf("  5. Полный анализ и отчёт\n");
    printf("  6. Сбросить фильтр (вернуть все записи)\n");
    printf("  0. Выход\n\n");
    printf("Выберите действие: ");

    char buf[32];
    read_line(buf, sizeof(buf));
    if (buf[0] == '\0') return -1;

    char *endptr;
    long ch = strtol(buf, &endptr, 10);
    if (*endptr != '\0') return -1;

    return (int)ch;
}

void mode_show_all(LogEntry *arr, int n) {
    clrscr();
    printf("Текущие записи (%d шт.):\n\n", n);

    if (n == 0) {
        printf("Список записей пуст.\n");
    } else {
        for (int i = 0; i < n; i++) {
            printf("[%s %s] %-10s %s\n",
                   arr[i].date, arr[i].time_str,
                   arr[i].level, arr[i].text);
        }
    }

    pause();
}

void mode_filter(LogEntry *arr, int *n) {
    clrscr();
    printf("Фильтрация записей (сейчас в выборке: %d)\n", *n);
    printf("Оставьте поле пустым (нажмите Enter) для пропуска.\n\n");

    if (*n <= 0) {
        printf("Нет записей для фильтрации. Сначала сбросьте фильтр (пункт 6).\n");
        pause();
        return;
    }

    LogFilter fl;
    memset(&fl, 0, sizeof(fl));
    fl.h_from = -1;
    fl.h_to = -1;

    char buf[128];

    // фильтр по уровню
    printf("Уровень (INFO/WARNING/ERROR/CRITICAL): ");
    read_line(buf, sizeof(buf));
    if (buf[0] != '\0') {
        strncpy(fl.level, buf, sizeof(fl.level) - 1);
        fl.level[sizeof(fl.level) - 1] = '\0';
    }

    // фильтр по часам
    printf("Час начала (0-23, Enter = без фильтра): ");
    read_line(buf, sizeof(buf));
    if (buf[0] != '\0') {
        char *endptr;
        long h = strtol(buf, &endptr, 10);
        if (*endptr == '\0' && h >= 0 && h <= 23) {
            fl.h_from = (int)h;
        } else {
            printf("  [!] Некорректный час, фильтр начала пропущен.\n");
        }
    }

    printf("Час окончания (0-23, Enter = без фильтра): ");
    read_line(buf, sizeof(buf));
    if (buf[0] != '\0') {
        char *endptr;
        long h = strtol(buf, &endptr, 10);
        if (*endptr == '\0' && h >= 0 && h <= 23) {
            fl.h_to = (int)h;
        } else {
            printf("  [!] Некорректный час, фильтр окончания пропущен.\n");
        }
    }

    // фильтр по ключевому слову
    printf("Ключевое слово в тексте: ");
    read_line(buf, sizeof(buf));
    if (buf[0] != '\0') {
        strncpy(fl.kw, buf, sizeof(fl.kw) - 1);
        fl.kw[sizeof(fl.kw) - 1] = '\0';
    }

    // применяем фильтр
    LogEntry *dst = (LogEntry *)malloc(sizeof(LogEntry) * (*n));
    if (dst == NULL) {
        printf("Ошибка: не хватает памяти\n");
        pause();
        return;
    }

    int cnt = filter_entries(arr, *n, dst, *n, &fl);

    printf("\nНайдено записей: %d из %d\n\n", cnt, *n);
    for (int i = 0; i < cnt; i++) {
        printf("[%s %s] %-10s %s\n",
               dst[i].date, dst[i].time_str,
               dst[i].level, dst[i].text);
    }

    if (cnt > 0) {
        memcpy(arr, dst, sizeof(LogEntry) * cnt);
    }
    *n = cnt;

    free(dst);
    pause();
}

void mode_analyze(LogEntry *arr, int n) {
    clrscr();
    printf("Анализ: ошибки по часам и минутам (записей: %d)\n\n", n);

    Bucket hb[24];
    Bucket mb[60];

    by_hour(arr, n, hb);
    by_minute(arr, n, mb);

    printf("По часам:\n");
    draw_hourly(hb, 24);

    printf("\nПо минутам:\n");
    draw_minute(mb, 60);

    ErrMsg top[5];
    int t5n = top5_errors(arr, n, top, 5);

    printf("\nТоп-5 самых частых сбоев:\n");
    if (t5n == 0) {
        printf("  Сбоев (ERROR/CRITICAL) не найдено.\n");
    } else {
        for (int i = 0; i < t5n; i++) {
            printf("  %d. %s — %d раз(а)\n", i + 1, top[i].text, top[i].count);
        }
    }

    int pk = peak_hour(hb, 24);
    if (n == 0) {
        printf("\nНет записей для определения пика.\n");
    } else if (t5n > 0) {
        printf("\nпик %d часов, частый сбой: %s\n", pk, top[0].text);
    } else {
        printf("\nпик %d часов, сбоев не найдено\n", pk);
    }

    pause();
}

void mode_report(LogEntry *arr, int n) {
    clrscr();
    printf("Генерация отчёта...\n\n");

    Bucket hb[24];
    Bucket mb[60];

    by_hour(arr, n, hb);
    by_minute(arr, n, mb);

    ErrMsg top[5];
    int t5n = top5_errors(arr, n, top, 5);

    draw_hourly(hb, 24);
    draw_minute(mb, 60);

    printf("\nТоп-5 самых частых сбоев:\n");
    if (t5n == 0) {
        printf("  Сбоев (ERROR/CRITICAL) не найдено.\n");
    } else {
        for (int i = 0; i < t5n; i++) {
            printf("  %d. %s — %d раз(а)\n", i + 1, top[i].text, top[i].count);
        }
    }

    int pk = peak_hour(hb, 24);
    if (n == 0) {
        printf("\nНет записей для определения пика.\n");
    } else if (t5n > 0) {
        printf("\nпик %d часов, частый сбой: %s\n", pk, top[0].text);
    } else {
        printf("\nпик %d часов, сбоев не найдено\n", pk);
    }

    save_summary("summary.txt", hb, 24, mb, 60, top, t5n);

    pause();
}

void mode_full(LogEntry *arr, int n) {
    clrscr();
    printf("Полный анализ и отчёт\n\n");

    Bucket hb[24];
    Bucket mb[60];

    by_hour(arr, n, hb);
    by_minute(arr, n, mb);

    ErrMsg top[5];
    int t5n = top5_errors(arr, n, top, 5);

    draw_hourly(hb, 24);
    draw_minute(mb, 60);

    printf("\nТоп-5 самых частых сбоев:\n");
    if (t5n == 0) {
        printf("  Сбоев (ERROR/CRITICAL) не найдено.\n");
    } else {
        for (int i = 0; i < t5n; i++) {
            printf("  %d. %s — %d раз(а)\n", i + 1, top[i].text, top[i].count);
        }
    }

    int pk = peak_hour(hb, 24);
    if (n == 0) {
        printf("\nНет записей для определения пика.\n");
    } else if (t5n > 0) {
        printf("\nпик %d часов, частый сбой: %s\n", pk, top[0].text);
    } else {
        printf("\nпик %d часов, сбоев не найдено\n", pk);
    }

    save_summary("summary.txt", hb, 24, mb, 60, top, t5n);

    pause();
}
