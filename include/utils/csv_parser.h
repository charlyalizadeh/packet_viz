#ifndef PACKETVIZ_CSVPARSER_H
#define PACKETVIZ_CSVPARSER_H

#include "memory.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned int csv_width(const char *line, char sep);
int csv_parse_line(const char *line, char sep, int width, char ***line_parsed);
int csv_parse_file(void *dst, const char *path, char sep,
                   int (*f)(void *, char **, size_t, size_t, void *),
                   void *arg);

#endif
