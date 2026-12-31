/* fancc.c - main fancc interface */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#include "fancc.h"
#include "cli.h"
#include "diag.h"
#include "lexer.h"
#include "misc.h"
#include "token.h"
#include "ucpp/cpp.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

void preprocess_file(const char *fpath) {
    struct Lexer *lx = lexer_new();
    lexer_newfile(lx, fpath);
    FILE *outfile = fancc_fopen(cli_opts.outfile, "w");
    do {
        lexer_next(lx, &current_token);
        fprintf(outfile, "%.*s ", (int)current_token.spelling.len, current_token.spelling.text);
    } while (current_token.type != TOK_EOF);
    fputc('\n', outfile);

    lexer_destroy(lx);
    fclose(outfile);
}

int main(int argc, char *argv[]) {
    init_cpp();
    diag_init(stderr);
    cli_parse(argc, argv);
    preprocess_file(cli_opts.infile);
    cli_cleanup();
    return diag_state.errors == 0;
}
