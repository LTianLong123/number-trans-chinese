.PHONY: all run clean watch

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -O2 -g
SOURCES = main.c
TARGET = numbertranschinese

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	@./$(TARGET)

clean:
	rm -f $(TARGET)

watch:
	@ls *.c | entr -c make run
