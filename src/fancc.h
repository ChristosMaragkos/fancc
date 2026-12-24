/* fancc.h - main fancc interface header */
/* Copyright (c) 2026 Christos Maragkos. See LICENSE */

#ifndef FANCC_H
#define FANCC_H

#if defined(__GNUC__) || defined(__clang__)
#define __noreturn __attribute__((noreturn))
#elif !defined(__FANCC__)
#define __noreturn
#endif

int preprocess_file(const char *fpath);

#endif /* FANCC_H */
