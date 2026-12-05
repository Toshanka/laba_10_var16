// log_filter.h — модуль 2
// фильтрует записи по уровню, времени, ключевому слову

#ifndef LOG_FILTER_H
#define LOG_FILTER_H

#include "log_reader.h"

struct filter {
    char level[32];  // если пустой — без фильтра по уровню
    int h_from;      // час от, -1 = без ограничения
    int h_to;        // час до, -1 = без ограничения
    char kw[128];    // ключевое слово, если пустой — без фильтра
};

typedef struct filter LogFilter;

// применяет фильтр, возвращает кол-во отфильтрованных
int filter_entries(LogEntry *src, int n, LogEntry *dst, int max_dst, LogFilter *fl);

#endif
