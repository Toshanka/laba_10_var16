// log_analyzer.h — модуль 3
// считает ошибки по часам и минутам, находит топ-5

#ifndef LOG_ANALYZER_H
#define LOG_ANALYZER_H

#include "log_reader.h"

#define MAX_ERR_MSG 256
#define MAX_MSG 256

struct bucket {
    int key;      // час или минута
    int total;    // всего записей
    int info;     // INFO
    int warn;     // WARNING
    int error;    // ERROR + CRITICAL
};

typedef struct bucket Bucket;

struct err_msg {
    char text[MAX_MSG];
    int count;
};

typedef struct err_msg ErrMsg;

// считает по часам
int by_hour(LogEntry *arr, int n, Bucket *b);

// считает по минутам
int by_minute(LogEntry *arr, int n, Bucket *b);

// топ-5 самых частых ошибок
int top5_errors(LogEntry *arr, int n, ErrMsg *top, int max_top);

#endif
