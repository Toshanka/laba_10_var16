#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* "YYYY-MM-DD" */
static int valid_date(const char *s) {
    if (strlen(s) != 10) return 0;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) { if (s[i] != '-') return 0; }
        else                  { if (!isdigit((unsigned char)s[i])) return 0; }
    }
    return 1;
}

/* "HH:MM:SS" */
static int valid_time(const char *s) {
    if (strlen(s) != 8) return 0;
    for (int i = 0; i < 8; i++) {
        if (i == 2 || i == 5) { if (s[i] != ':') return 0; }
        else                  { if (!isdigit((unsigned char)s[i])) return 0; }
    }
    return 1;
}

/* уровень: только заглавные латинские буквы, непустой */
static int valid_level(const char *s) {
    if (s[0] == '\0') return 0;
    for (int i = 0; s[i]; i++)
        if (!isupper((unsigned char)s[i])) return 0;
    return 1;
}

int main(void) {
    char line[5000];
    FILE *f = fopen("server_log.txt", "r");
    if (f == NULL) {
        fprintf(stderr, "Ошибка: не удалось открыть файл 'server_log.txt'\n");
        return EXIT_FAILURE;
    }

    int lineno = 0;
    while (fgets(line, sizeof(line), f) != NULL) {
        lineno++;

        char date[16], tstr[16], level[64];
        int pos = 0;

        /* %n запишет позицию сразу после уровня */
        int n = sscanf(line, "%10s %8s %63s%n", date, tstr, level, &pos);

        /* битая строка — пропускаем */
        if (n != 3 || !valid_date(date) || !valid_time(tstr) || !valid_level(level))
            continue;

        /* текст: всё после уровня, без ведущих пробелов и без \r\n в конце */
        char *text = line + pos;
        while (*text == ' ' || *text == '\t') text++;

        size_t len = strlen(text);
        while (len > 0 && isspace((unsigned char)text[len - 1]))
            text[--len] = '\0';

        printf("Время: %s %s | Уровень: %s | Текст: %s\n",
               date, tstr, level, text);
    }

    fclose(f);
    return 0;
}