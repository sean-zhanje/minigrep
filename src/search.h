#ifndef SEARCH_H
#define SEARCH_H

#include <stdbool.h>

char* to_lowercase(char *str);

bool line_matches(const char *line, const char *query, bool ignore_case, bool whole_word);

bool is_word_char(char c);

bool find_match(const char *line, const char *query, bool whole_word);

#endif

