#include <stdio.h>
#include <stdlib.h>
#include "search.h"
#include "options.h"
#include <sys/types.h>
#include <stdbool.h>

int main(int argc, char *argv[]) {
    SearchOptions options = {0}; // Initialize all options to false

    int query_index = parse_options(argc, argv, &options);
    if (query_index == -1) {
        return 1;
    }

    if (argc != query_index + 2) {
        fprintf(stderr, "Usage: %s [-nclq] <query> <file>\n", argv[0]);
        return 1;
    }

    const char *query = argv[query_index];
    const char *filename = argv[query_index + 1];
    char *line = NULL;
    size_t capacity = 0;
    size_t line_number = 0;
    ssize_t line_length;
    size_t match_count = 0;
    if (query[0] == '\0') {
        fprintf(stderr, "Error: Query string cannot be empty\n");
        return 1;
    }

    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }


    while ((line_length = getline(&line, &capacity, file)) != -1) {
        line_number++;
        
        if (line_matches(line, query)) {
            match_count++;
            if (options.quiet) {
                fclose(file);
                free(line);
                return 0; // Exit immediately if quiet mode is enabled and a match is found
            }
            if (options.list_filename) {
                printf("%s\n", filename);
                break; // Exit after printing the filename if matches were found
            }
            if (!options.count_matches && !options.list_filename) {
                if (options.show_line_numbers) {
                    printf("%zu: %s", line_number, line);
                } else {
                    printf("%s", line);
                }

                if (line_length > 0 && line[line_length - 1] != '\n') {
                    putchar('\n'); // Print a newline if the line doesn't end with one
                }
            }
        }
    }

    if (ferror(file)) {
        perror("Error reading file");
        fclose(file);
        free(line);
        return 1;
    }
    
    if (options.count_matches && !options.list_filename) {
            printf("%zu\n", match_count);
    }

    fclose(file);
    free(line);
    if (options.quiet && match_count == 0) {
        return 1; // Return 1 if quiet mode is enabled and no matches were found
    }
    return 0;

}
