/* fancc.c - main fancc interface */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#include "fancc.h"
#include "diag.h"
#include "ucpp/cpp.h"
#include <errno.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool pp_ready = false;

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

/* (re)init the preprocessor for the next translation unit */
static void init_tu(struct lexer_state *ls, const char *fpath) {
    no_special_macros = 0; /* define __FILE__, __LINE__, __STDC__ */
    c99_compliant = 1;     /* __STDC_VERSION__ = 199901L */
    c99_hosted = 1;
    emit_dependencies = 0;
    emit_defines = 0;
    emit_assertions = 0;
    emit_output = stderr;

    /*
     * reset macro tables
     * 0 = no #assert support since it's not in c99
     */
    init_tables(0);
    init_include_path(NULL);
    set_init_filename((char *)fpath, 1);

    init_lexer_state(ls);
    init_lexer_mode(ls);

    /*
     * #assert is not in c99
     * FIXME: handle pragma
     */
    ls->flags &= ~HANDLE_ASSERTIONS;
    ls->flags |= LINE_NUM;
    define_macro(ls, "__FANCC__=1");

    ls->input = fopen(fpath, "r");
    if (!ls->input) {
        fatal_error("Could not open file '%s' with error message: '%s'", fpath, strerror(errno));
    }
    enter_file(ls, ls->flags);
}

/* TODO: report success/failure based on diagnostics emitted now that we implement ucpp diagnostics */
bool preprocess_file(const char *fpath) {
    struct lexer_state ls;
    int r;
    bool success = true;

    /* init_cpp needs to run once per process */
    if (!pp_ready) {
        pp_ready = 1;
        init_cpp();
    }

    init_tu(&ls, fpath);

    while (1) {
        r = lex(&ls);
        if (r == CPPERR_EOF) {
            break;
        } else if (r != 0) {
            success = false;
            continue;
        }
    }

    if (check_cpp_errors(&ls) != 0) {
        success = false;
    }
    free_lexer_state(&ls);

    return success;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fatal_error("Usage: %s <file>\n", argv[1]);
    }
    return preprocess_file(argv[1]) ? EXIT_SUCCESS : EXIT_FAILURE;
}
