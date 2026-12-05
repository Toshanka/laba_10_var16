// log_report.h — модуль 4
// рисует столбики и сохраняет summary.txt

#ifndef LOG_REPORT_H
#define LOG_REPORT_H

#include "log_analyzer.h"

#define MAX_BAR 40

// нарисовать столбики по часам
void draw_hourly(Bucket *b, int cnt);

// нарисовать столбики по минутам
void draw_minute(Bucket *b, int cnt);

// сохранить summary.txt
void save_summary(char *fname, Bucket *hb, int hc, Bucket *mb, int mc, ErrMsg *top, int t5n);

// найти пиковый час
int peak_hour(Bucket *b, int cnt);

#endif
