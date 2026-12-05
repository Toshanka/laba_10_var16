// menu.c — меню программы
// тут всё меню и режимы

#include "menu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// очистить экран
void clrscr(void) {
    system("cls");
}

// пауза
void pause(void) {
    printf("\nНажмите Enter для продолжения...");
    getchar();
}

// показать меню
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
    printf("  0. Выход\n\n");
    printf("Выберите действие: ");

    int ch;
    scanf("%d", &ch);
    while (getchar() != '\n');  // очистить буфер
    return ch;
}

// режим 1 — показать все
void mode_show_all(LogEntry *arr, int n) {
    clrscr();
    printf("Все записи (%d шт.):\n\n", n);

    for (int i = 0; i < n; i++) {
        printf("[%s %s] %-10s %s\n",
               arr[i].date, arr[i].time_str,
               arr[i].level, arr[i].text);
    }

    pause();
}

// режим 2 — фильтр
void mode_filter(LogEntry *arr, int *n) {
    clrscr();
    printf("Фильтрация записей\n");
    printf("Оставьте поле пустым для пропуска.\n\n");

    LogFilter fl;
    memset(&fl, 0, sizeof(fl));
    fl.h_from = -1;
    fl.h_to = -1;

    char buf[64];

    // фильтр по уровню
    printf("Уровень (INFO/WARNING/ERROR/CRITICAL): ");
    fgets(buf, sizeof(buf), stdin);
    int len = strlen(buf);
    while (len > 0 && (buf[len-1] == '\n' || buf[len-1] == '\r')) buf[--len] = '\0';
    if (len > 0) strcpy(fl.level, buf);

    // фильтр по часам
    int h;
    printf("Час начала (0-23, Enter = без фильтра): ");
    scanf("%d", &h);
    while (getchar() != '\n');
    if (h >= 0 && h <= 23) fl.h_from = h;

    printf("Час окончания (0-23, Enter = без фильтра): ");
    scanf("%d", &h);
    while (getchar() != '\n');
    if (h >= 0 && h <= 23) fl.h_to = h;

    // фильтр по ключевому слову
    printf("Ключевое слово в тексте: ");
    fgets(buf, sizeof(buf), stdin);
    len = strlen(buf);
    while (len > 0 && (buf[len-1] == '\n' || buf[len-1] == '\r')) buf[--len] = '\0';
    if (len > 0) strcpy(fl.kw, buf);

    // применяем фильтр
    LogEntry *dst = (LogEntry *)malloc(sizeof(LogEntry) * (*n));
    if (dst == NULL) {
        printf("Ошибка: не хватает памяти\n");
        return;
    }

    int cnt = filter_entries(arr, *n, dst, *n, &fl);

    printf("\nНайдено записей: %d из %d\n\n", cnt, *n);
    for (int i = 0; i < cnt; i++) {
        printf("[%s %s] %-10s %s\n",
               dst[i].date, dst[i].time_str,
               dst[i].level, dst[i].text);
    }

    // обновляем массив
    memcpy(arr, dst, sizeof(LogEntry) * cnt);
    *n = cnt;

    free(dst);
    pause();
}

// режим 3 — анализ
void mode_analyze(LogEntry *arr, int n) {
    clrscr();
    printf("Анализ: ошибки по часам и минутам\n\n");

    Bucket hb[24];
    Bucket mb[60];

    by_hour(arr, n, hb);
    by_minute(arr, n, mb);

    // столбики по часам
    printf("По часам:\n");
    draw_hourly(hb, 24);

    // столбики по минутам
    printf("\nПо минутам:\n");
    draw_minute(mb, 60);

    // топ-5
    ErrMsg top[5];
    int t5n = top5_errors(arr, n, top, 5);

    printf("\nТоп-5 самых частых сбоев:\n");
    for (int i = 0; i < t5n; i++) {
        printf("  %d. %s — %d раз(а)\n", i + 1, top[i].text, top[i].count);
    }

    // пик
    int pk = peak_hour(hb, 24);
    printf("\nпик %d часов, частый сбой: %s\n", pk, top[0].text);

    pause();
}

// режим 4 — отчёт
void mode_report(LogEntry *arr, int n) {
    clrscr();
    printf("Генерация отчёта...\n\n");

    Bucket hb[24];
    Bucket mb[60];

    by_hour(arr, n, hb);
    by_minute(arr, n, mb);

    ErrMsg top[5];
    int t5n = top5_errors(arr, n, top, 5);

    // выводим
    draw_hourly(hb, 24);
    draw_minute(mb, 60);

    printf("\nТоп-5 самых частых сбоев:\n");
    for (int i = 0; i < t5n; i++) {
        printf("  %d. %s — %d раз(а)\n", i + 1, top[i].text, top[i].count);
    }

    int pk = peak_hour(hb, 24);
    printf("\nпик %d часов, частый сбой: %s\n", pk, top[0].text);

    // сохраняем
    save_summary("summary.txt", hb, 24, mb, 60, top, t5n);

    pause();
}

// режим 5 — полный анализ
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
    for (int i = 0; i < t5n; i++) {
        printf("  %d. %s — %d раз(а)\n", i + 1, top[i].text, top[i].count);
    }

    int pk = peak_hour(hb, 24);
    printf("\nпик %d часов, частый сбой: %s\n", pk, top[0].text);

    save_summary("summary.txt", hb, 24, mb, 60, top, t5n);

    pause();
}
