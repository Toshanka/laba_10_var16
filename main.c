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

    // выделяем память
    LogEntry *arr = (LogEntry *)malloc(sizeof(LogEntry) * MAX_N);
    if (arr == NULL) {
        printf("Ошибка: не хватает памяти\n");
        system("pause");
        return 1;
    }

    // читаем файл
    int n = read_log(LOG_FILE, arr, MAX_N);
    if (n < 0) {
        free(arr);
        system("pause");
        return 1;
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
    free(arr);

    return 0;
}
