/* arena.h - general-purpose arena allocator */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#ifndef ARENA_H
#define ARENA_H

#include "fancc.h"
#include <stddef.h>

/*
 * this arena allocator is intentionally left barebones
 * so all parts of the compiler can layer on their own
 * allocation and alignment rules.
 */

#ifndef ARENABLOCK_SIZE
#define ARENABLOCK_SIZE 256
#endif

struct ArenaBlock {
    struct ArenaBlock *next;
    size_t used;
    unsigned char data[ARENABLOCK_SIZE];
};

struct Arena {
    struct ArenaBlock *head;
    struct ArenaBlock *tail;
};

struct ArenaSnapshot {
    struct ArenaBlock *block;
    size_t used;
};

/* allocate the first block */
void arena_init(struct Arena *__notnull arena);

/* add a new block to the tail */
void arena_new_block(struct Arena *__notnull arena);

/* reset all blocks to zero used space but do not free them */
void arena_empty(struct Arena *__notnull arena);

/* free all blocks. does not free the arena itself */
void arena_destroy(struct Arena *__notnull arena);

/* record how much space the arena's last block has left (for a temporary allocation) */
#define arena_snapshot(arena)                                                                                \
    (struct ArenaSnapshot) {                                                                                 \
        (arena).tail, (arena).tail->used                                                                     \
    }

#define arena_snapshot_restore(snap) ((snap).block->used = (snap).used)

#endif
