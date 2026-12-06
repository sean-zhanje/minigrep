#include <string.h>
#include "search.h"

bool line_matches(const char *line, const char *query) {
    return strstr(line, query) != NULL;
}