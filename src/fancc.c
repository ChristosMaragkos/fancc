/* fancc.c - main fancc interface */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#include "fancc.h"
#include "error.h"
#include "ucpp/cpp.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>

static int pp_ready;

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
        frontend_error(ERR_INPUTFILE, fpath, strerror(errno));
    }
    enter_file(ls, ls->flags);
}

int preprocess_file(const char *fpath) {
    struct lexer_state ls;
    int r;
    int failed = 0;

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
            failed = 1;
            continue;
        }
        /* TODO: adapt token */
        fprintf(stdout, "%ld:%d\n", ls.ctok->line, ls.ctok->type);
    }

    if (check_cpp_errors(&ls) != 0) {
        failed = 1;
    }
    free_lexer_state(&ls);

    return !failed;
}

int main(void) {
    return preprocess_file("a.c");
}
