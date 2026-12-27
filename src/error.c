/* error.c - print and format errors to stderr */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#include "error.h"
#include "fancc.h"
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define ERRCODE_ISVALID(errcode, maxerrs, errlist) ((errcode) < (maxerrs) && ((errlist)[(errcode)]))

static void verror(unsigned int errcode, unsigned int maxerrs, const char *errlist[], va_list args) {
    bool isvalid = ERRCODE_ISVALID(errcode, maxerrs, errlist);
    const char *fmt = isvalid ? errlist[errcode] : "Unknown error code (%u)";

    fputs("Compilation failed:\n", stderr);
    if (isvalid) {
        vfprintf(stderr, fmt, args);
    } else {
        fprintf(stderr, fmt, errcode);
    }
    fputc('\n', stderr);
}

static const char *frontend_errors[] = {"Input file '%s' could not be opened with error:\n\t\"%s\""};
#define FRONTEND_ERRCOUNT (sizeof(frontend_errors) / sizeof(frontend_errors[0]))

void __noreturn frontend_error(unsigned int errcode, ...) {
    va_list vl;
    va_start(vl, errcode);
    verror(errcode, FRONTEND_ERRCOUNT, frontend_errors, vl);
    va_end(vl);
    exit(EXIT_FAILURE);
}
