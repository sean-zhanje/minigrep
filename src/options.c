#include "options.h"
#include <stdio.h>

int parse_options(int argc, char *argv[], SearchOptions *options) {
    for (int i = 1; i < argc; i++) {
        if (argv[i][0] == '-') {
            if (argv[i][1] == '\0') {
                fprintf(stderr, "Error: Invalid option '-'\n");
                return -1;
            }
            for (int j = 1; argv[i][j] != '\0'; j++) {
                switch (argv[i][j]) {
                    case 'n':
                        options->show_line_numbers = true;
                        break;
                    case 'c':
                        options->count_matches = true;
                        break;
                    case 'l':
                        options->list_filename = true;
                        break;
                    case 'q':
                        options->quiet = true;
                        break;
                    case 'i':
                        options->ignore_case = true;
                        break;
                    case 'v':
                        options->invert_match = true;
                        break;
                    case 'w':
                        options->whole_word = true;
                        break;
                    default:
                        fprintf(stderr, "Unknown option: -%c\n", argv[i][j]);
                        return -1;
                }
            }
        } else {
            return i; // Return the index of the first non-option argument  
        }
    }
    return -1;
}