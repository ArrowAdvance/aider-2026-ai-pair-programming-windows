#ifndef PL_ENTRY_H_28AF376D
#define PL_ENTRY_H_28AF376D

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "aider-2026-1b3ac519"
#define PL_VER "0.86.0"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif
