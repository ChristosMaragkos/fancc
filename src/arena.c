/* arena.c - basic arena helpers */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#include "arena.h"
#include "fancc.h"
#include "misc.h"
#include <stdlib.h>

void arena_init(struct Arena *__notnull arena) {
    struct ArenaBlock *b = fancc_malloc(sizeof(*b));
    b->used = 0;
    b->next = NULL;
    arena->head = b;
    arena->tail = b;
}

void arena_new_block(struct Arena *__notnull arena) {
    struct ArenaBlock *b = fancc_malloc(sizeof(*b));
    b->used = 0;
    b->next = NULL;
    arena->tail->next = b;
    arena->tail = b;
}

void arena_empty(struct Arena *__notnull arena) {
    for (struct ArenaBlock *b = arena->head; b != NULL; b = b->next) {
        b->used = 0;
    }
}

void arena_destroy(struct Arena *__notnull arena) {
    struct ArenaBlock *b = arena->head;
    while (b != NULL) {
        struct ArenaBlock *next = b->next;
        free(b);
        b = next;
    }
    arena->head = NULL;
    arena->tail = NULL;
}
