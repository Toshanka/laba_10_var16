# Makefile для проекта "Журнал сервера"

CC = gcc
CFLAGS = -Wall -Wextra

TARGET = log_analyzer
SRCS = main.c log_reader.c log_filter.c log_analyzer.c log_report.c menu.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET) *.o summary.txt

run: $(TARGET)
	./$(TARGET)
