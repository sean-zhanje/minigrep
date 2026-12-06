#include <stdio.h>
#include <stdlib.h>
#include "search.h"
#include <stdbool.h>
#include <sys/types.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <query> <file>\n", argv[0]);
        return 1;
    }

    const char *query = argv[1];
    const char *filename = argv[2];
    char *line = NULL;
    size_t capacity = 0;
    size_t line_number = 0;
    ssize_t line_length;
    bool skip_empty_lines = true; // Set to true to skip empty lines

    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    if (query[0] == '\0') {
        fprintf(stderr, "Error: Query string cannot be empty\n");
        fclose(file);
        return 1;
    }

    while ((line_length = getline(&line, &capacity, file)) != -1) {
        line_number++;
        if (skip_empty_lines && (line[0] == '\0' || line[0] == '\n')) {
            continue; // Skip empty lines
        }
        
        if (line_matches(line, query)) {
            printf("%zu: %s", line_number, line);

            if (line_length > 0 && line[line_length - 1] != '\n') {
                putchar('\n'); // Print a newline if the line doesn't end with one
            }
        }
    }

    if (ferror(file)) {
        perror("Error reading file");
        fclose(file);
        free(line);
        return 1;
    }

    fclose(file);
    free(line);
    return 0;
}
