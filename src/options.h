#ifndef OPTIONS_H
#define OPTIONS_H

#include <stdbool.h>

typedef struct {
    bool show_line_numbers;
    bool count_matches;
    bool list_filename;
    bool quiet;
} SearchOptions;


int parse_options(int argc, char *argv[], SearchOptions *options);


#endif