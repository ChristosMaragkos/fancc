/* diag.c - the diagnostic emitter and ucpp diagnostic implementations */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */
/* TODO: color output depending on diagnostic type */

#include "diag.h"
#include "token.h"
#include "ucpp/cpp.h"
#include "ucpp/mem.h"
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct DiagState diag_state = {0, 0};

void diag_error(struct SourceLoc loc, const char *fmt, ...) {
    va_list vl;
    fprintf(DIAG_STREAM, "%s:%lu: error: ", loc.file->name, loc.line);
    va_start(vl, fmt);
    vfprintf(DIAG_STREAM, fmt, vl);
    fputc('\n', DIAG_STREAM);
    va_end(vl);
    diag_state.errors++;
}

void diag_warn(struct SourceLoc loc, const char *fmt, ...) {
    va_list vl;
    fprintf(DIAG_STREAM, "%s:%lu: warning: ", loc.file->name, loc.line);
    va_start(vl, fmt);
    vfprintf(DIAG_STREAM, fmt, vl);
    fputc('\n', DIAG_STREAM);
    va_end(vl);
    diag_state.warnings++;
}

void __noreturn fatal_error(const char *fmt, ...) {
    va_list vl;
    fputs("fancc: error: ", DIAG_STREAM);
    va_start(vl, fmt);
    vfprintf(DIAG_STREAM, fmt, vl);
    fputc('\n', DIAG_STREAM);
    va_end(vl);
    exit(EXIT_FAILURE);
}

void __noreturn internal_error(const char *file, long line, const char *fmt, ...) {
    va_list vl;
    fputs("fancc: internal compiler error: ", DIAG_STREAM);
    fprintf(DIAG_STREAM, "fancc@%s:%lu: internal compiler error: ", file, line);
    va_start(vl, fmt);
    vfprintf(DIAG_STREAM, fmt, vl);
    va_end(vl);
    fputs("\nPlease contact the maintainers with this diagnostic message.\n", DIAG_STREAM);
    exit(EXIT_FAILURE);
}

void ucpp_error(long line, char *fmt, ...) {
    va_list vl;
    va_start(vl, fmt);
    if (line > 0) {
        fprintf(DIAG_STREAM, "%s:%lu: error: ", current_filename, line);
    } else if (line == 0) {
        fprintf(DIAG_STREAM, "%s: error: ", current_filename);
    } else {
        fputs("preprocessor error: ", DIAG_STREAM);
    }

    vfprintf(DIAG_STREAM, fmt, vl);
    fputc('\n', DIAG_STREAM);
    if (line >= 0) {
        struct stack_context *sc = report_context();
        for (size_t i = 0; sc[i].line >= 0; i++) {
            fprintf(DIAG_STREAM, "\tincluded from %s:%lu\n", sc[i].long_name ? sc[i].long_name : sc[i].name,
                    sc[i].line);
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
        fprintf(DIAG_STREAM, "%s:%lu: warning: ", current_filename, line);
    } else if (line == 0) {
        fprintf(DIAG_STREAM, "%s: warning: ", current_filename);
    } else {
        fputs("preprocessor warning: ", DIAG_STREAM);
    }

    vfprintf(DIAG_STREAM, fmt, vl);
    fputc('\n', DIAG_STREAM);
    if (line >= 0) {
        struct stack_context *sc = report_context();
        for (size_t i = 0; sc[i].line >= 0; i++) {
            fprintf(DIAG_STREAM, "\tincluded from %s:%lu\n", sc[i].long_name ? sc[i].long_name : sc[i].name,
                    sc[i].line);
        }
        freemem(sc);
    }
    va_end(vl);
    diag_state.warnings++;
}

void __noreturn ucpp_ouch(char *fmt, ...) {
    va_list vl;
    va_start(vl, fmt);
    fprintf(DIAG_STREAM, "%s: fatal preprocessor error: ", current_filename);
    vfprintf(DIAG_STREAM, fmt, vl);
    fputc('\n', DIAG_STREAM);
    va_end(vl);
    exit(EXIT_FAILURE);
}
