CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2 -Isrc

SRC_DIR = src
SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/log_reader.c $(SRC_DIR)/log_filter.c $(SRC_DIR)/log_analyzer.c $(SRC_DIR)/log_report.c $(SRC_DIR)/menu.c
OBJS = $(SRCS:.c=.o)
TARGET = log_analyzer.exe

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	del /Q $(SRC_DIR)\*.o $(TARGET) 2>nul || rm -f $(SRC_DIR)/*.o $(TARGET)

.PHONY: all clean
