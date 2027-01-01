/* diag.h - structs and methods to emit diagnostics to a file or stream */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#ifndef DIAG_H
#define DIAG_H

#include "fancc.h"
#include "token.h"
#include <stdio.h>

struct SourceLoc {
    const struct SourceFile *file;
    long line;
};

struct DiagState {
    FILE *stream;
    unsigned int errors;
    unsigned int warnings;
    unsigned int max_warnings;
};

typedef enum {
    ERR_INVALID_CHAR,
    ERR_BAD_PREPROC_TOK,
} Error;

typedef enum {
    WARN_NONE_FOR_NOW,
} Warning;

/* accumulates amount of warnings and errors reached */
extern struct DiagState diag_state;

/*
 * show diagnostic emitter where to print output
 * (though most likely this'll always be stderr)
 */
void diag_init(FILE *__notnull stream);

void diag_error(struct SourceLoc loc, Error error, ...);
void diag_warn(struct SourceLoc loc, Warning warning, ...);

/* environment errors (file-open, args) */
void __noreturn fatal_error(const char *fmt, ...);

/* internal compiler errors that have nothing to do with the input, such as malloc failing */
void __noreturn internal_error(const char *file, long line, const char *fmt, ...);
#define INTERNAL_ERR(msg, ...) internal_error(__FILE__, __LINE__, msg, __VA_ARGS__)

#endif /* DIAG_H */
