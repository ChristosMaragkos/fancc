/* lexer.h - lexer public API and related defs */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#ifndef LEXER_H
#define LEXER_H

#include "ucpp/cpp.h"
#include <stdbool.h>
#include <stddef.h>

/* TODO: Fill in with the rest of the keywords */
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

struct SourceFile {
    const char *name;
};

/*
 * ucpp spits out identifiers and keywords as NAME tokens.
 * the fancc lexer processes those into a global CToken instance
 * identifiers (mostly symbols) later have their spelling
 * duplicated into the symbol table in the parser when the token is
 * consumed, because the lifetime of the CToken's spelling
 * only lasts until we fetch the next token
 */
struct CToken {
    TokenType type;
    struct StringSlice spelling;
    long line;
    struct SourceFile *file;
};

extern struct CToken current_token;

/* TODO: Use __notnull? */
struct Lexer {
    struct lexer_state ls;
    struct SourceFile **files;
    size_t files_count;
    size_t maxfiles;
    struct SourceFile *current_file;
    bool eof;
};

/*
 * open a new file and allocate its info in the sourcefile buffer
 * also initialize the lexer and the preprocessor if this is the first file
 */
void lexer_newfile(struct Lexer *lx, const char *fpath);
/* consume the next token from the preprocessor and adapt it to a CToken */
void lexer_next(struct Lexer *lx, struct CToken *out);
/* free the sourcefile array and preprocessor state */
void lexer_destroy(struct Lexer *lx);

#endif /* LEXER_H */
