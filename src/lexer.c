/* lexer.c - adapt ucpp tokens into a representation the parser can work with */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#include "lexer.h"
#include "diag.h"
#include "fancc.h"
#include "ucpp/cpp.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct CToken current_token;
static bool lx_ready = false;

#define INIT_MAXFILES 16
#define KEYWORD_COUNT (TOK_SEMIC - TOK_KWIF)

#define SET_EOF(lx, ls, tok)                                                                                 \
    tok->type = TOK_EOF;                                                                                     \
    tok->spelling = (struct StringSlice){NULL, 0};                                                           \
    tok->line = ls->line;                                                                                    \
    tok->file = lx->current_file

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

static void lx_init(struct Lexer *lx) {
    lx->maxfiles = INIT_MAXFILES;
    lx->files = fancc_malloc(sizeof(struct SourceFile *) * INIT_MAXFILES);
    lx->files_count = 0;
    lx->eof = false;
    lx->current_file = NULL;
}

static struct SourceFile *lx_add_file(struct Lexer *lx, const char *fpath) {
    if (lx->files_count == lx->maxfiles) {
        lx->maxfiles *= 2;
        lx->files = fancc_realloc(lx->files, lx->maxfiles * sizeof(struct SourceFile *));
    }
    struct SourceFile *sf = fancc_malloc(sizeof(struct SourceFile));
    sf = fancc_malloc(sizeof(struct SourceFile));
    sf->name = fancc_strdup(fpath);
    lx->files[lx->files_count++] = sf;
    return sf;
}

void lexer_newfile(struct Lexer *lx, const char *fpath) {
    if (!lx_ready) {
        lx_ready = true;
        init_cpp();
    }

    lx_init(lx);
    struct lexer_state *ls = &lx->ls;

    no_special_macros = 0; /* define __FILE__, __LINE__, __STDC__ */
    c99_compliant = 1;     /* __STDC_VERSION__ = 199901L */
    c99_hosted = 1;
    emit_dependencies = 0;
    emit_defines = 0;
    emit_assertions = 0;
    emit_output = DIAG_STREAM;

    /*
     * reset macro tables
     * 0 = no #assert support since it's not in c99
     */
    init_tables(0);
    init_include_path(NULL);
    set_init_filename((char *)fpath, 1);

    init_lexer_state(ls);
    init_lexer_mode(ls);

    /*
     * #assert is not in c99
     * FIXME: handle pragma
     */
    ls->flags &= ~HANDLE_ASSERTIONS;
    ls->flags |= LINE_NUM;
    define_macro(ls, "__FANCC__=1");

    ls->input = fancc_fopen(fpath, "r");
    enter_file(ls, ls->flags);
}

/*
 * returns true if the text of the number-token is a float literal,
 * or false if it is an integer.
 */
static bool number_is_float(const char *s) {
    bool hex = (s[0] == '0') && (s[1] == 'x' || s[1] == 'X');

    for (const char *p = s; *p != '\0'; p++) {
        if (*p == '.') {
            return true;
        }

        if (hex) {
            if (*p == 'p' || *p == 'P') {
                return true;
            }
        } else if (*p == 'e' || *p == 'E') {
            return true;
        }
    }
    return false;
}

static TokenType keyword_token(const char *name) {
    for (int i = 0; i < KEYWORD_COUNT; i++) {
        if (strcmp(name, reserved_spellings[i]) == 0) {
            return (TokenType)((int)TOK_KWIF + i);
        }
    }
    /* if not a recognized reserved keyword, make it an identifier */
    return TOK_IDENT;
}

static bool set_reserved(struct CToken *out, TokenType type) {
    const char *txt = reserved_spellings[type - TOK_KWIF];
    out->type = type;
    out->spelling.text = txt;
    out->spelling.len = strlen(txt);
    return true;
}

static bool set_spelling(struct CToken *out, TokenType type, const char *s) {
    out->type = type;
    out->spelling.text = s;
    out->spelling.len = strlen(s);
    return true;
}

static bool adapt_token(struct token *in, struct CToken *out) {
    TokenType kw;

    switch (in->type) {
        /* reserved words are also spat out as NAME */
        case NAME:
            kw = keyword_token(in->name);
            if (kw != TOK_IDENT) {
                return set_reserved(out, kw);
            }
            return set_spelling(out, TOK_IDENT, in->name);
        case NUMBER:
            return set_spelling(out, number_is_float(in->name) ? TOK_FLOLIT : TOK_INTLIT, in->name);
        case STRING:
            return set_spelling(out, TOK_STRLIT, in->name);
        case CHAR:
            return set_spelling(out, TOK_CHARLIT, in->name);
        case SLASH:
            return set_reserved(out, TOK_SLASH);
        case ASSLASH:
            return set_reserved(out, TOK_SLASHEQ);
        case MINUS:
            return set_reserved(out, TOK_MINUS);
        case MMINUS:
            return set_reserved(out, TOK_DEC);
        case ASMINUS:
            return set_reserved(out, TOK_MINUSEQ);
        case ARROW:
            return set_reserved(out, TOK_ARROW);
        case PLUS:
            return set_reserved(out, TOK_PLUS);
        case PPLUS:
            return set_reserved(out, TOK_INC);
        case ASPLUS:
            return set_reserved(out, TOK_PLUSEQ);
        case LT:
            return set_reserved(out, TOK_LT);
        case LEQ:
            return set_reserved(out, TOK_LE);
        case LSH:
            return set_reserved(out, TOK_SHL);
        case ASLSH:
            return set_reserved(out, TOK_SHLEQ);
        case GT:
            return set_reserved(out, TOK_GT);
        case GEQ:
            return set_reserved(out, TOK_GE);
        case RSH:
            return set_reserved(out, TOK_SHR);
        case ASRSH:
            return set_reserved(out, TOK_SHREQ);
        case ASGN:
            return set_reserved(out, TOK_ASSIGN);
        case SAME:
            return set_reserved(out, TOK_EQ);
        case NOT:
            return set_reserved(out, TOK_TILDE);
        case NEQ:
            return set_reserved(out, TOK_NEQ);
        case AND:
            return set_reserved(out, TOK_AMPER);
        case LAND:
            return set_reserved(out, TOK_DOUBAMP);
        case ASAND:
            return set_reserved(out, TOK_AMPEREQ);
        case OR:
            return set_reserved(out, TOK_PIPE);
        case LOR:
            return set_reserved(out, TOK_DOUBPIPE);
        case ASOR:
            return set_reserved(out, TOK_PIPEEQ);
        case PCT:
            return set_reserved(out, TOK_PCNT);
        case ASPCT:
            return set_reserved(out, TOK_PCNTEQ);
        case STAR:
            return set_reserved(out, TOK_STAR);
        case ASSTAR:
            return set_reserved(out, TOK_STAREQ);
        case CIRC:
            return set_reserved(out, TOK_CARET);
        case ASCIRC:
            return set_reserved(out, TOK_CARETEQ);
        case LNOT:
            return set_reserved(out, TOK_EXCLAM);
        case LBRA:
            return set_reserved(out, TOK_LBRACE);
        case RBRA:
            return set_reserved(out, TOK_RBRACE);
        case LBRK:
            return set_reserved(out, TOK_LBRACK);
        case RBRK:
            return set_reserved(out, TOK_RBRACK);
        case LPAR:
            return set_reserved(out, TOK_LPAREN);
        case RPAR:
            return set_reserved(out, TOK_RPAREN);
        case COMMA:
            return set_reserved(out, TOK_COMMA);
        case QUEST:
            return set_reserved(out, TOK_KWQUESTION);
        case SEMIC:
            return set_reserved(out, TOK_SEMIC);
        case COLON:
            return set_reserved(out, TOK_COLON);
        case DOT:
            return set_reserved(out, TOK_DOT);
        case MDOTS:
            return set_reserved(out, TOK_TRIDOT);

        case CONTEXT:
        case NEWLINE:
        case COMMENT:
        case OPT_NONE:
            return false;
        case BUNCH:
            diag_error((struct SourceLoc){out->file, out->line}, "Invalid character or token '%s'", in->name);
            return false;
        default:
            diag_error((struct SourceLoc){out->file, out->line}, "Unexpected preprocessor token type %d ",
                       in->type);
            return false;
    }
}

void lexer_next(struct Lexer *lx, struct CToken *out) {
    struct lexer_state *ls = &lx->ls;

    if (lx->eof) {
        SET_EOF(lx, ls, out);
        return;
    }

    /* loop until a valid token is received */
    while (true) {
        /* fetch next ucpp token */
        int result = lex(ls);
        if (result == CPPERR_EOF) {
            lx->eof = true;
            check_cpp_errors(ls);
            SET_EOF(lx, ls, out);
            return;
        }
        if (result != 0) {
            /* ucpp callbacks emit diagnostics automatically */
            continue;
        }

        struct token *in = ls->ctok;

        if (in->type == CONTEXT) {
            lx->current_file = lx_add_file(lx, in->name);
        }
        if (in->type == NEWLINE) {
            continue;
        }

        out->line = in->line;
        out->file = lx->current_file;
        out->spelling = (struct StringSlice){NULL, 0};

        if (!adapt_token(in, out)) {
            /* not a valid C token, skip it and accumulate diagnostics */
            continue;
        }
        /* this is a C token the caller can consume */
        return;
    }
}

void lexer_destroy(struct Lexer *lx) {
    free_lexer_state(&lx->ls);
    for (size_t i = 0; i < lx->files_count; i++) {
        free((char *)lx->files[i]->name);
        free(lx->files[i]);
    }
    free(lx->files);
}
