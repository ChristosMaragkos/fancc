/* lexer.c - adapt ucpp tokens into a representation the parser can work with */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#include "lexer.h"

static const char *reserved_spellings[] = {
    "if",         "else",   "for",      "while",    "do",       "switch", "case",   "default", "break",
    "continue",   "return", "typedef",  "enum",     "struct",   "union",  "inline", "static",  "const",
    "sizeof",     "goto",   "register", "volatile", "restrict", "auto",   "extern", "void",    "signed",
    "unsigned",   "char",   "short",    "int",      "long",     "float",  "double", "_Bool",   "_Complex",
    "_Imaginary", ";",      ":",        "?",        "=",        "(",      ")",      "{",       "}",
    "[",          "]",      ".",        "->",       ",",        "...",    "==",     "!=",      "<",
    ">",          "<=",     ">=",       "!",        "&&",       "||",     "+",      "-",       "*",
    "/",          "%",      "++",       "--",       "&",        "|",      "^",      "~",       "<<",
    ">>",         "+=",     "-=",       "*=",       "/=",       "%=",     "&=",     "|=",      "^=",
    "<<=",        ">>=",
};

void adapt_token(struct token *in, struct CToken *out) {
}
