/* token.h - token struct and related types */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#ifndef TOKEN_H
#define TOKEN_H

/* TODO: Fill in with the rest of the keywords */
#include <stddef.h>
typedef enum {
    /* keywords */
    TOK_KWIF,
    TOK_KWELSE,
    TOK_KWFOR,
    TOK_KWWHILE,
    TOK_KWDO,
    TOK_KWCASE,
    TOK_KWSWITCH,
    TOK_KWRETURN,
    TOK_KWTYPEDEF,
    TOK_KWENUM,
    TOK_KWSTRUCT,
    TOK_KWUNION,

    /* reserved type names */
    TOK_KWVOID,
    TOK_KWSIGNED,
    TOK_KWUNSIGNED,
    TOK_KWCHAR,
    TOK_KWSHORT,
    TOK_KWINT,
    TOK_KWLONG,
    TOK_KWFLOAT,
    TOK_KWDOUBLE,

    /* punctuation */
    TOK_SEMIC,
    TOK_COLON,
    TOK_ASSIGN,

    /* literals */
    TOK_INTLIT,
    TOK_FLOLIT,
    TOK_CHARLIT,
    TOK_STRLIT,

    /*
     * identifiers are anything else that is not recognized
     * (variable names, function names, target-specific qualifiers)
     */
    TOK_IDENT,

    TOK_EOF,
} TokenType;

struct StringSlice {
    const char *text;
    size_t len; /* for string literals with embedded null bytes */
};

struct CToken {
    TokenType type;
    struct StringSlice spelling;
};

#endif /* TOKEN_H */
