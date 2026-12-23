#ifndef EXC_CORE_H
#define EXC_CORE_H

#include <stddef.h>

/* Evaluate one expression line.
 * Returns 0 on success and stores the value in *result.
 * On error returns a nonzero code (2 syntax, 3 div0, 4 depth, 5 fault, 6 range),
 * stores the 0-based byte offset in *offset and the error name in *errname. */
int exc_eval_line(const char *line, size_t len, long *result, long *offset,
                  const char **errname);

#endif
