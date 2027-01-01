/* diag.c - the diagnostic emitter and ucpp diagnostic implementations */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */
/* TODO: color output depending on diagnostic type */

#include "diag.h"
#include "cli.h"
#include "token.h"
#include "ucpp/cpp.h"
#include "ucpp/mem.h"
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct DiagState diag_state;

static const char *const errors[] = {
#include "messages/errors.h"
};

static const char *const warnings[] = {
#include "messages/warnings.h"
};

void diag_init(FILE *__notnull stream) {
    diag_state.stream = stream;
    diag_state.errors = 0;
    diag_state.warnings = 0;
    diag_state.max_warnings = 10;
}

static inline void diag_emitv(const char *fmt, va_list vl) {
    vfprintf(diag_state.stream, fmt, vl);
    fputc('\n', diag_state.stream);
}

static void accumulate_error(void) {
    if (++diag_state.errors >= diag_state.max_warnings && diag_state.max_warnings != 0) {
        fputs("fancc: maximum amount of errors reached, aborting...\n", diag_state.stream);
        exit(EXIT_FAILURE);
    }
}

void diag_error(struct SourceLoc loc, Error error, ...) {
    va_list vl;
    fprintf(diag_state.stream, "%s:%lu: error: ", loc.file->name, loc.line);
    va_start(vl, error);
    diag_emitv(errors[error], vl);
    va_end(vl);
    accumulate_error();
}

void diag_warn(struct SourceLoc loc, Warning warning, ...) {
    va_list vl;
    va_start(vl, warning);
    if (FLAG_PRESENT(WARNINGS_AS_ERRORS)) {
        fprintf(diag_state.stream, "%s:%lu: error: ", loc.file->name, loc.line);
        accumulate_error();
    } else {
        fprintf(diag_state.stream, "%s:%lu: warning: ", loc.file->name, loc.line);
        diag_state.warnings++;
    }
    diag_emitv(warnings[warning], vl);
    va_end(vl);
}

void __noreturn fatal_error(const char *fmt, ...) {
    va_list vl;
    fputs("fancc: error: ", diag_state.stream);
    va_start(vl, fmt);
    vfprintf(diag_state.stream, fmt, vl);
    fputc('\n', diag_state.stream);
    va_end(vl);
    exit(EXIT_FAILURE);
}

void __noreturn internal_error(const char *file, long line, const char *fmt, ...) {
    va_list vl;
    fprintf(diag_state.stream, "fancc@%s:%lu: internal compiler error: ", file, line);
    va_start(vl, fmt);
    vfprintf(diag_state.stream, fmt, vl);
    va_end(vl);
    fputs("\nPlease contact the maintainers with this diagnostic message.\n", diag_state.stream);
    exit(EXIT_FAILURE);
}

void ucpp_error(long line, char *fmt, ...) {
    va_list vl;
    va_start(vl, fmt);
    if (line > 0) {
        fprintf(diag_state.stream, "%s:%lu: error: ", current_filename, line);
    } else if (line == 0) {
        fprintf(diag_state.stream, "%s: error: ", current_filename);
    } else {
        fputs("preprocessor error: ", diag_state.stream);
    }

    vfprintf(diag_state.stream, fmt, vl);
    fputc('\n', diag_state.stream);
    if (line >= 0) {
        struct stack_context *sc = report_context();
        for (size_t i = 0; sc[i].line >= 0; i++) {
            fprintf(diag_state.stream, "\tincluded from %s:%lu\n",
                    sc[i].long_name ? sc[i].long_name : sc[i].name, sc[i].line);
        }
        freemem(sc);
    }
    va_end(vl);
    diag_state.errors++;
}

void ucpp_warning(long line, char *fmt, ...) {
    va_list vl;
    va_start(vl, fmt);
    if (line > 0) {
        fprintf(diag_state.stream, "%s:%lu: warning: ", current_filename, line);
    } else if (line == 0) {
        fprintf(diag_state.stream, "%s: warning: ", current_filename);
    } else {
        fputs("preprocessor warning: ", diag_state.stream);
    }

    vfprintf(diag_state.stream, fmt, vl);
    fputc('\n', diag_state.stream);
    if (line >= 0) {
        struct stack_context *sc = report_context();
        for (size_t i = 0; sc[i].line >= 0; i++) {
            fprintf(diag_state.stream, "\tincluded from %s:%lu\n",
                    sc[i].long_name ? sc[i].long_name : sc[i].name, sc[i].line);
        }
        freemem(sc);
    }
    va_end(vl);
    diag_state.warnings++;
}

void __noreturn ucpp_ouch(char *fmt, ...) {
    va_list vl;
    va_start(vl, fmt);
    fprintf(diag_state.stream, "%s: fatal preprocessor error: ", current_filename);
    vfprintf(diag_state.stream, fmt, vl);
    fputc('\n', diag_state.stream);
    va_end(vl);
    exit(EXIT_FAILURE);
}
