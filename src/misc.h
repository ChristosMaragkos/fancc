/* misc.h - header for helper functions */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#ifndef MISC_H
#define MISC_H

#include "fancc.h"
#include <stdbool.h>
#include <stdio.h>

/*
 * returns true if the string is a float literal,
 * or false if it is an integer.
 */
bool number_is_float(const char *s);

/* allocate "size" bytes of memory. */
void *__notnull fancc_malloc(size_t size);

/* allocate "nmemb" elements of "size" bytes each */
void *__notnull fancc_calloc(size_t nmemb, size_t size);

/* re-allocate the previously allocated block in "ptr", making it "size" bytes long */
void *__notnull fancc_realloc(void *ptr, size_t size);

/* duplicates the null-terminated string in "str" */
char *__notnull fancc_strdup(const char *str);

FILE *__notnull fancc_fopen(const char *restrict fpath, const char *restrict modes);

#endif /* MISC_H */
