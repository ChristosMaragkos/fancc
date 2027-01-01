/* misc.h - various helper functions */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#include "misc.h"
#include "diag.h"
#include <errno.h>
#include <stdlib.h>
#include <string.h>

bool number_is_float(const char *s) {
    bool hex = (s[0] == '0') && (s[1] == 'x' || s[1] == 'X');

    for (const char *p = s; *p != '\0'; p++) {
        if (*p == '.') {
            return true;
        }

        if (hex) {
            if (*p == 'p' || *p == 'P') {
                return true;
            }
        } else if (*p == 'e' || *p == 'E') {
            return true;
        }
    }
    return false;
}

void *__notnull fancc_malloc(size_t size) {
    void *out = malloc(size);
    if (!out) {
        INTERNAL_ERR("malloc of %zu bytes failed with error: %s", size, strerror(errno));
    }
    return out;
}

void *__notnull fancc_calloc(size_t nmemb, size_t size) {
    void *out = calloc(nmemb, size);
    if (!out) {
        INTERNAL_ERR("calloc of %zu bytes failed with error: %s", size, strerror(errno));
    }
    return out;
}

void *__notnull fancc_realloc(void *ptr, size_t size) {
    void *out = realloc(ptr, size);
    if (!out) {
        INTERNAL_ERR("realloc of %zu bytes failed with error: %s", size, strerror(errno));
    }
    return out;
}

char *__notnull fancc_strdup(const char *str) {
    size_t len = strlen(str);
    char *out = malloc(len + 1);
    if (!out) {
        INTERNAL_ERR("strdup of %zu bytes failed with error: %s", len + 1, strerror(errno));
    }

    return strcpy(out, str);
}

FILE *__notnull fancc_fopen(const char *restrict fpath, const char *restrict modes) {
    FILE *out = fopen(fpath, modes);
    if (!out) {
        INTERNAL_ERR("Could not open file '%s' with error message: '%s'", fpath, strerror(errno));
    }
    return out;
}
