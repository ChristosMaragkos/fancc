/* lexer.c - adapt ucpp tokens into a representation the parser can work with */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#include "lexer.h"
#include "cli.h"
#include "diag.h"
#include "fancc.h"
#include "token.h"
#include "ucpp/cpp.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct Lexer {
    struct lexer_state ls;
    struct SourceFile **files;
    size_t files_count;
    size_t maxfiles;
    struct SourceFile *current_file;
    bool eof;
};

struct CToken current_token;
static bool lx_ready = false;

#define INIT_MAXFILES 16
#define RESERVED_NAME_COUNT (TOK_SEMIC - TOK_KWIF)

static const struct StringSlice eof = {"", 0};

#define SET_EOF(lx, ls, tok)                                                                                 \
    tok->type = TOK_EOF;                                                                                     \
    tok->spelling = eof;                                                                                     \
    tok->line = ls->line;                                                                                    \
    tok->file = lx->current_file

static const char *keywords[] = {
    "if",       "else",       "for",        "while",      "do",       "switch",    "case",
    "default",  "break",      "continue",   "return",     "typedef",  "enum",      "struct",
    "union",    "inline",     "static",     "const",      "sizeof",   "goto",      "register",
    "volatile", "restrict",   "auto",       "extern",     "void",     "signed",    "unsigned",
    "char",     "short",      "int",        "long",       "float",    "double",    "_Bool",
    "_Complex", "_Imaginary", "__noreturn", "__noinline", "__packed", "__alignof", "__notnull",
};

static struct SourceFile *lx_add_file(struct Lexer *lx, const char *fpath) {
    if (lx->files_count == lx->maxfiles) {
        lx->maxfiles *= 2;
        lx->files = fancc_realloc(lx->files, lx->maxfiles * sizeof(struct SourceFile *));
    }
    struct SourceFile *sf = fancc_malloc(sizeof(struct SourceFile));
    sf->name = fancc_strdup(fpath);
    lx->files[lx->files_count++] = sf;
    return sf;
}

struct Lexer *__notnull lexer_new(void) {
    struct Lexer *lx = fancc_malloc(sizeof(*lx));
    lx->maxfiles = INIT_MAXFILES;
    lx->files = fancc_malloc(sizeof(struct SourceFile *) * INIT_MAXFILES);
    lx->files_count = 0;
    lx->eof = false;
    lx->current_file = NULL;
    return lx;
}

void lexer_newfile(struct Lexer *lx, const char *fpath) {
    if (!lx_ready) {
        lx_ready = true;
        init_cpp();
    }

    struct lexer_state *ls = &lx->ls;

    no_special_macros = 0; /* define __FILE__, __LINE__, __STDC__ */
    c99_compliant = 1;     /* __STDC_VERSION__ = 199901L */
    c99_hosted = 1;
    emit_dependencies = 0;
    emit_defines = 0;
    emit_assertions = 0;
    emit_output = diag_state.stream;
    ucpp_bin_literals = !FEATURE_DISABLED(NO_BIN_LITERALS);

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

/* check if a NAME ucpp token is a known keyword or a generic identifier */
static TokenType resolve_name(const char *name) {
    for (int i = 0; i < RESERVED_NAME_COUNT; i++) {
        if (strcmp(name, keywords[i]) == 0) {
            return (TokenType)(i);
        }
    }
    return TOK_IDENT;
}

static bool set_fixed(struct CToken *out, TokenType type) {
    out->type = type;
    out->spelling = (struct StringSlice){NULL, 0};
    return true;
}

/*
 * TODO: for identifiers and literals we should copy their string
 * into an arena because the parser will require lookahead
 */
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
            kw = resolve_name(in->name);
            if (kw != TOK_IDENT) {
                return set_fixed(out, kw);
            }
            return set_spelling(out, TOK_IDENT, in->name);
        case NUMBER:
            return set_spelling(out, number_is_float(in->name) ? TOK_FLOLIT : TOK_INTLIT, in->name);
        case STRING:
            return set_spelling(out, TOK_STRLIT, in->name);
        case CHAR:
            return set_spelling(out, TOK_CHARLIT, in->name);
        case SLASH:
            return set_fixed(out, TOK_SLASH);
        case ASSLASH:
            return set_fixed(out, TOK_SLASHEQ);
        case MINUS:
            return set_fixed(out, TOK_MINUS);
        case MMINUS:
            return set_fixed(out, TOK_DEC);
        case ASMINUS:
            return set_fixed(out, TOK_MINUSEQ);
        case ARROW:
            return set_fixed(out, TOK_ARROW);
        case PLUS:
            return set_fixed(out, TOK_PLUS);
        case PPLUS:
            return set_fixed(out, TOK_INC);
        case ASPLUS:
            return set_fixed(out, TOK_PLUSEQ);
        case LT:
            return set_fixed(out, TOK_LT);
        case LEQ:
            return set_fixed(out, TOK_LE);
        case LSH:
            return set_fixed(out, TOK_SHL);
        case ASLSH:
            return set_fixed(out, TOK_SHLEQ);
        case GT:
            return set_fixed(out, TOK_GT);
        case GEQ:
            return set_fixed(out, TOK_GE);
        case RSH:
            return set_fixed(out, TOK_SHR);
        case ASRSH:
            return set_fixed(out, TOK_SHREQ);
        case ASGN:
            return set_fixed(out, TOK_ASSIGN);
        case SAME:
            return set_fixed(out, TOK_EQ);
        case NOT:
            return set_fixed(out, TOK_TILDE);
        case NEQ:
            return set_fixed(out, TOK_NEQ);
        case AND:
            return set_fixed(out, TOK_AMPER);
        case LAND:
            return set_fixed(out, TOK_DOUBAMP);
        case ASAND:
            return set_fixed(out, TOK_AMPEREQ);
        case OR:
            return set_fixed(out, TOK_PIPE);
        case LOR:
            return set_fixed(out, TOK_DOUBPIPE);
        case ASOR:
            return set_fixed(out, TOK_PIPEEQ);
        case PCT:
            return set_fixed(out, TOK_PCNT);
        case ASPCT:
            return set_fixed(out, TOK_PCNTEQ);
        case STAR:
            return set_fixed(out, TOK_STAR);
        case ASSTAR:
            return set_fixed(out, TOK_STAREQ);
        case CIRC:
            return set_fixed(out, TOK_CARET);
        case ASCIRC:
            return set_fixed(out, TOK_CARETEQ);
        case LNOT:
            return set_fixed(out, TOK_EXCLAM);
        case LBRA:
            return set_fixed(out, TOK_LBRACE);
        case RBRA:
            return set_fixed(out, TOK_RBRACE);
        case LBRK:
            return set_fixed(out, TOK_LBRACK);
        case RBRK:
            return set_fixed(out, TOK_RBRACK);
        case LPAR:
            return set_fixed(out, TOK_LPAREN);
        case RPAR:
            return set_fixed(out, TOK_RPAREN);
        case COMMA:
            return set_fixed(out, TOK_COMMA);
        case QUEST:
            return set_fixed(out, TOK_KWQUESTION);
        case SEMIC:
            return set_fixed(out, TOK_SEMIC);
        case COLON:
            return set_fixed(out, TOK_COLON);
        case DOT:
            return set_fixed(out, TOK_DOT);
        case MDOTS:
            return set_fixed(out, TOK_TRIDOT);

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
            continue;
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
