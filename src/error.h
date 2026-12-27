/* error.h - print and format errors to stderr */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#ifndef ERROR_H
#define ERROR_H

#include "fancc.h"

enum {
    ERR_INPUTFILE = 0,
};

void __noreturn frontend_error(unsigned int errcode, ...);

#endif /* ERROR_H */
