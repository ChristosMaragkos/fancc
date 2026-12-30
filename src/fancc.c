/* fancc.c - main fancc interface */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#include "fancc.h"
#include "diag.h"
#include "lexer.h"
#include "token.h"
#include <errno.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
        fatal_error("Could not open file '%s' with error message: '%s'", fpath, strerror(errno));
    }
    return out;
}

bool preprocess_file(const char *fpath) {
    struct Lexer lx;
    lexer_newfile(&lx, fpath);
    do {
        lexer_next(&lx, &current_token);
        fprintf(stdout, "Token: \"%.*s\" at line %lu (file %s)\n", (int)current_token.spelling.len,
                current_token.spelling.text, current_token.line, current_token.file->name);
    } while (current_token.type != TOK_EOF);

    lexer_destroy(&lx);
    return diag_state.errors == 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fatal_error("Usage: %s <file>\n", argv[0]);
    }
    return preprocess_file(argv[1]) ? EXIT_SUCCESS : EXIT_FAILURE;
}
