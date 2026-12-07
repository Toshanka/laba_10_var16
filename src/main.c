// main.c — главная функция
// тут всё запускается

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "log_reader.h"
#include "log_filter.h"
#include "log_analyzer.h"
#include "log_report.h"
#include "menu.h"

#define LOG_FILE "server_log.txt"

int main(void) {
    printf("Загрузка %s...\n", LOG_FILE);

    // выделяем память под исходный и рабочий массивы
    LogEntry *orig = (LogEntry *)malloc(sizeof(LogEntry) * MAX_N);
    LogEntry *arr = (LogEntry *)malloc(sizeof(LogEntry) * MAX_N);
    if (orig == NULL || arr == NULL) {
        printf("Ошибка: не хватает памяти\n");
        free(orig);
        free(arr);
        system("pause");
        return 1;
    }

    // читаем файл
    int orig_n = read_log(LOG_FILE, orig, MAX_N);
    if (orig_n < 0) {
        free(orig);
        free(arr);
        system("pause");
        return 1;
    }

    // копируем в рабочий массив
    int n = orig_n;
    if (n > 0) {
        memcpy(arr, orig, sizeof(LogEntry) * n);
    }

    printf("Прочитано записей: %d\n\n", n);
    system("pause");

    // главное меню — бесконечный цикл
    while (1) {
        int choice = show_menu();

        if (choice == 1) {
            mode_show_all(arr, n);
        }
        else if (choice == 2) {
            mode_filter(arr, &n);
        }
        else if (choice == 3) {
            mode_analyze(arr, n);
        }
        else if (choice == 4) {
            mode_report(arr, n);
        }
        else if (choice == 5) {
            mode_full(arr, n);
        }
        else if (choice == 6) {
            n = orig_n;
            if (n > 0) {
                memcpy(arr, orig, sizeof(LogEntry) * n);
            }
            printf("\nФильтр сброшен! Восстановлено записей: %d\n", n);
            pause();
        }
        else if (choice == 0) {
            printf("До свидания!\n");
            break;
        }
        else {
            printf("Неверный выбор!\n");
            pause();
        }
    }

    // освобождаем память
    free(orig);
    free(arr);

    return 0;
}
