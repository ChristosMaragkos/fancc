/* cli.h - config structs and functions */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#ifndef CLI_H
#define CLI_H

#include <stdbool.h>
#include <stdint.h>

#define FEATURE_DISABLED(ext) ((cli_opts.disabled_features) & (ext))
#define NO_BIN_LITERALS (1ul)

struct Config {
    uint32_t disabled_features;
    const char *infile;
    const char *outfile;
};

/* after cli_parse is called, this contains all validated options */
extern struct Config cli_opts;

/*
 * Parse the options passed from the command line and populate 'cli_opts' with them
 * returns true if no diagnostic errors were emitted, or false otherwise
 */
void cli_parse(int argc, char *argv[]);

/*
 * free output file path if needed
 */
void cli_cleanup(void);

#endif /* CLI_H */
