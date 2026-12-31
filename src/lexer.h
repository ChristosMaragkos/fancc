/* lexer.h - lexer public API and related defs */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#ifndef LEXER_H
#define LEXER_H

#include "token.h"
#include "ucpp/cpp.h"
#include <stdbool.h>
#include <stddef.h>

/* TODO: replace with 4-token lookahead buffer */
extern struct CToken current_token;

/* TODO: Use __notnull? */
struct Lexer {
    struct lexer_state ls;
    struct SourceFile **files;
    size_t files_count;
    size_t maxfiles;
    struct SourceFile *current_file;
    bool eof;
};

/* open a new file and initialize the lexer and the preprocessor if this is the first file */
void lexer_newfile(struct Lexer *lx, const char *fpath);
/* consume the next token from the preprocessor and adapt it to a CToken */
void lexer_next(struct Lexer *lx, struct CToken *out);
/* free the sourcefile array and preprocessor state */
void lexer_destroy(struct Lexer *lx);

#endif /* LEXER_H */
