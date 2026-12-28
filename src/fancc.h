/* fancc.h - main fancc interface */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#ifndef FANCC_H
#define FANCC_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

/*
 * when compiling with gcc or clang use their native attributes.
 * fancc implements these as qualifiers hence the naming
 *
 * notnull is the exception because neither of the mainstream
 * compilers has something equivalent to it
 */
#if defined(__GNUC__) || defined(__clang__)
#define __noreturn __attribute__((noreturn))
#define __noinline __attribute__((noinline))
#define __packed __attribute__((packed))
#define __notnull
#elif !defined(__FANCC__)
#define __noreturn
#define __noinline
#define __packed
#define __notnull
#endif

/*
 * Memory allocation and IO wrappers.
 * None of these ever return NULL. If the allocation fails we bail.
 */

/* allocate "size" bytes of memory. */
void *__notnull fancc_malloc(size_t size);
/* allocate "nmemb" elements of "size" bytes each */
void *__notnull fancc_calloc(size_t nmemb, size_t size);
/*
 * re-allocate the previously allocated block in "ptr", making it "size" bytes long
 * NOTE: This function can return the same pointer that was passed to it.
 */
void *__notnull fancc_realloc(void *ptr, size_t size);
/* duplicates the null-terminated string in "str" */
char *__notnull fancc_strdup(const char *str);

FILE *__notnull fancc_fopen(const char *restrict fpath, const char *restrict modes);

bool preprocess_file(const char *fpath);

#endif /* FANCC_H */
