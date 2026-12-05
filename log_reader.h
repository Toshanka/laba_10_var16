// log_reader.h — модуль 1
// читает лог файл и парсит строки

#ifndef LOG_READER_H
#define LOG_READER_H

#include <stdio.h>

#define MAX_N 100000
#define MAX_STR 512
#define MAX_LINE 2048

struct entry {
    char date[11];
    char time_str[9];
    int hour;
    int minute;
    char level[32];
    char text[MAX_STR];
};

typedef struct entry LogEntry;

// функция читает файл, возвращает кол-во записей
int read_log(char *fname, LogEntry *arr, int max_n);

#endif
