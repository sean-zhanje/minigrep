CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Werror -Wpedantic -g -D_POSIX_C_SOURCE=200809L
TARGET = minigrep

SRC = src/main.c src/search.c src/options.c
$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

test: $(TARGET)
	bash tests/test.sh

clean:
	rm -f $(TARGET)

.PHONY: clean test