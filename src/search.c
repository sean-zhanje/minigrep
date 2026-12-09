#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "search.h"


char* to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = (char)tolower((unsigned char)str[i]);
    }
    return str;
}

bool is_word_char(char c) {
    return isalnum((unsigned char)c) || c == '_';
}

bool find_match(const char *line, const char *query, bool whole_word) {
    size_t query_len = strlen(query);
    const char *pos = line;

    while ((pos = strstr(pos, query)) != NULL) {
        if (!whole_word) {
            return true;
        }

        bool start_ok = (pos == line) || !is_word_char(pos[-1]);
        bool end_ok = !is_word_char(pos[query_len]);

        if (start_ok && end_ok) {
            return true;
        }

        pos++; // keep looking from the next char
    }
    return false;
}

bool line_matches(const char *line, const char *query, bool ignore_case, bool whole_word) {
    if (ignore_case) {
        char *duplicate_line = strdup(line);
        char *duplicate_query = strdup(query);
        if (!duplicate_line || !duplicate_query) {
            free(duplicate_line);
            free(duplicate_query);
            return false; // Memory allocation failed
        }
        bool found = find_match(to_lowercase(duplicate_line),
                                to_lowercase(duplicate_query),
                                whole_word);
        free(duplicate_line);
        free(duplicate_query);
        return found;
    }
    return find_match(line, query, whole_word);
}