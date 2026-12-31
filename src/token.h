/* token.h - processed token definitions */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#ifndef TOKEN_H
#define TOKEN_H

#include <stddef.h>

typedef enum {
    /* keywords */
    TOK_KWIF,
    TOK_KWELSE,
    TOK_KWFOR,
    TOK_KWWHILE,
    TOK_KWDO,
    TOK_KWSWITCH,
    TOK_KWCASE,
    TOK_KWDEFAULT,
    TOK_KWBREAK,
    TOK_KWCONTINUE,
    TOK_KWRETURN,
    TOK_KWTYPEDEF,
    TOK_KWENUM,
    TOK_KWSTRUCT,
    TOK_KWUNION,
    TOK_KWINLINE,
    TOK_KWSTATIC,
    TOK_KWCONST,
    TOK_KWSIZEOF,
    TOK_KWGOTO,
    TOK_KWREGISTER,
    TOK_KWVOLATILE,
    TOK_KWRESTRICT,
    TOK_KWAUTO,
    TOK_KWEXTERN,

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
    TOK_KWBOOL,      /* _Bool */
    TOK_KWCOMPLEX,   /* _Complex */
    TOK_KWIMAGINARY, /* _Imaginary */

    /* extension identifiers */
    TOK_NORETURN,
    TOK_NOINLINE,
    TOK_PACKED,
    TOK_ALIGNOF,
    TOK_NOTNULL,

    /* punctuation */
    TOK_SEMIC,
    TOK_COLON,
    TOK_KWQUESTION,
    TOK_ASSIGN,
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_LBRACE, /* { */
    TOK_RBRACE, /* } */
    TOK_LBRACK, /* [ */
    TOK_RBRACK, /* ] */
    TOK_DOT,
    TOK_ARROW,
    TOK_COMMA,
    TOK_TRIDOT,

    /* logical operators */
    TOK_EQ,
    TOK_NEQ,
    TOK_LT,
    TOK_GT,
    TOK_LE,
    TOK_GE,
    TOK_EXCLAM, /* logical NOT */
    TOK_DOUBAMP,
    TOK_DOUBPIPE,

    /* mathematical operators */
    TOK_PLUS,
    TOK_MINUS,
    TOK_STAR,
    TOK_SLASH,
    TOK_PCNT,
    TOK_INC,
    TOK_DEC,

    /* bitwise operators */
    TOK_AMPER,
    TOK_PIPE,
    TOK_CARET,
    TOK_TILDE,
    TOK_SHL,
    TOK_SHR,

    /* compound assignment (+= -= *= /= %= &= |= ^=) */
    TOK_PLUSEQ,
    TOK_MINUSEQ,
    TOK_STAREQ,
    TOK_SLASHEQ,
    TOK_PCNTEQ,
    TOK_AMPEREQ,
    TOK_PIPEEQ,
    TOK_CARETEQ,
    TOK_SHLEQ,
    TOK_SHREQ,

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

/*
 * ucpp spits out identifiers and keywords as NAME tokens.
 * The fancc lexer processes those into a lookahead buffer
 * and identifier tokens get their strings duplicated for safe lookahead
 * since the spelling of a ucpp token gets wiped when we fetch the next one
 */
struct CToken {
    TokenType type;
    struct StringSlice spelling;
    long line;
    struct SourceFile *file;
};

struct SourceFile {
    const char *name;
};

#endif /* TOKEN_H */
