// menu.h — меню программы

#ifndef MENU_H
#define MENU_H

#include "log_reader.h"
#include "log_filter.h"
#include "log_analyzer.h"
#include "log_report.h"

// показать главное меню, вернуть выбор
int show_menu(void);

// очистить экран
void clrscr(void);

// пауза
void pause(void);

// режим 1: показать все записи
void mode_show_all(LogEntry *arr, int n);

// режим 2: фильтровать
void mode_filter(LogEntry *arr, int *n);

// режим 3: анализ
void mode_analyze(LogEntry *arr, int n);

// режим 4: отчёт
void mode_report(LogEntry *arr, int n);

// режим 5: полный анализ
void mode_full(LogEntry *arr, int n);

#endif
