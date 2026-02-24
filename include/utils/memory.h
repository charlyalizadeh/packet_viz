#ifndef PACKETVIZ_MEMORY_H
#define PACKETVIZ_MEMORY_H

#include <stdio.h>
#include <stdlib.h>

void free_str_array(char **arr);
void *emalloc(size_t size);
void *ecalloc(size_t n, size_t size);

#endif
