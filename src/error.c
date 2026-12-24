/* error.c - print and format errors to stderr */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#include "error.h"
#include "fancc.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#define FRONTEND_ERRORS 1
const char *frontend_errors[FRONTEND_ERRORS] = {"Input file '%s' could not be opened with error:\n\t\"%s\""};

__noreturn void frontend_error(unsigned int errcode, ...) {
    const char *fmt = (errcode >= FRONTEND_ERRORS || !frontend_errors[errcode]) ? "Unknown error code (%u)"
                                                                                : frontend_errors[errcode];
    va_list vl;
    va_start(vl, errcode);
    if (errcode >= FRONTEND_ERRORS || !frontend_errors[errcode]) {
        fprintf(stderr, fmt, errcode);
    } else {
        vfprintf(stderr, fmt, vl);
    }
    va_end(vl);
    exit(EXIT_FAILURE);
}
