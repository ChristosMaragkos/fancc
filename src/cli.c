/* cli.c - command line option parser */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#include "cli.h"
#include "diag.h"
#include "misc.h"
#include <stdlib.h>
#include <string.h>

struct Config cli_opts;

static bool outfile_needs_free = false;
static const char default_out_ext[] = ".asm";

struct FlagOption {
    const char *flag;
    uint32_t mask_clear; /* which bits to clear */
    uint32_t mask_set;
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
                if (i + 1 >= argc) {
                    fatal_error("expected filename after -o");
                }

                /* NOTE: this overwrites outfile with the last -o provided. Intended. */
                cli_opts.outfile = argv[++i];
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
