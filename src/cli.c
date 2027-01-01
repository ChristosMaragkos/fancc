/* cli.c - command line option parser */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#include "cli.h"
#include "diag.h"
#include "misc.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>

struct Config cli_opts;

static bool outfile_needs_free = false;
static const char default_out_ext[] = ".asm";

struct FlagOption {
    const char *flag;
    unsigned long mask_clear; /* which bits to clear */
    unsigned long mask_set;
};

static const struct FlagOption all_flags[] = {
    {"--no-binary-literals", 0ul, NO_BIN_LITERALS   },
    {"--dump-tokens",        0ul, DUMP_TOKENS       },
    {"--warnings-as-errors", 0ul, WARNINGS_AS_ERRORS},
};
#define DISABLE_FLAGS_COUNT ((int)(sizeof(all_flags) / sizeof(all_flags[0])))

static char *derive_outfile(const char *in) {
    const char *base = strrchr(in, '/');
    base = base ? base + 1 : in;

    const char *dot = strrchr(base, '.');
    size_t noext_len = (dot != NULL && dot != base) ? (size_t)(dot - in) : strlen(in);

    char *out = fancc_malloc(noext_len + sizeof(default_out_ext)); /* filename.asm */
    memcpy(out, in, noext_len);
    memcpy(out + noext_len, default_out_ext, sizeof(default_out_ext));
    return out;
}

/* parse a decimal integer. I'd put this in misc.c but I need instant abort when erroring here */
static unsigned int parse_uint(const char *val, const char *opt) {
    unsigned long value = 0ul;
    char first = *val;

    if (first < '0' || first > '9') {
        fatal_error("expected a number after option '%s'", opt);
    }

    for (const char *num = val; *num != '\0'; num++) {
        unsigned int digit;

        if (*num < '0' || *num > '9') {
            fatal_error("expected a number after option '%s'", opt);
        }

        digit = (unsigned int)(*num - '0');
        if (value > ((unsigned long)UINT_MAX - digit) / 10) {
            fatal_error("value '%s' too large for option '%s' (limit is %u)", val, opt, UINT_MAX);

            value = value * 10 + digit;
        }
    }

    return (unsigned int)value;
}

void cli_parse(int argc, char *argv[]) {
    bool args_end = false;

    if (argc < 2) {
        fatal_error("\nusage: %s [options] file.c", argv[0]);
    }

    cli_opts = (struct Config){0};

    for (int i = 1; i < argc; i++) {
        const char *arg = argv[i];
        if (!args_end && (strcmp(arg, "--") == 0)) {
            args_end = true;
            continue;
        }

        if (!args_end && arg[0] == '-' && arg[1] != '\0') {
            /* -o <file> */
            if (arg[1] == 'o' && arg[2] == '\0') {
                if (++i >= argc) {
                    fatal_error("expected filename after option -o");
                }

                cli_opts.outfile = argv[i];
                goto found;
            }

            /* --max-errors=N or --max-errors N */
            /* TODO: extract this into a helper for other arguments with similar format */
            if (strncmp(arg, "--max-errors", 12) == 0 && (arg[12] == '=' || arg[12] == '\0')) {
                const char *value;
                if (arg[12] == '=') {
                    value = arg + 13;
                } else {
                    if (++i >= argc) {
                        fatal_error("expected ");
                    }
                    value = argv[i];
                }
                diag_state.max_warnings = parse_uint(value, "--max-errors");
                goto found;
            }

            /* disable feature flags */
            for (int j = 0; j < DISABLE_FLAGS_COUNT; j++) {
                const struct FlagOption *fop = &all_flags[j];
                if (strcmp(arg, fop->flag) == 0) {
                    cli_opts.flags &= ~fop->mask_clear;
                    cli_opts.flags |= fop->mask_set;
                    goto found;
                }
            }

            fatal_error("unknown option: %s", arg);
        }

        if (cli_opts.infile != NULL) {
            fatal_error("more than one input file");
        }
        cli_opts.infile = arg;

    found:
        continue; /* why can't a compound statement end in a label...? */
    }

    if (cli_opts.infile == NULL) {
        fatal_error("no input file");
    }

    if (cli_opts.outfile == NULL) {
        outfile_needs_free = true;
        cli_opts.outfile = derive_outfile(cli_opts.infile);
    }
}

void cli_cleanup(void) {
    if (outfile_needs_free) {
        free((char *)cli_opts.outfile);
    }
}
