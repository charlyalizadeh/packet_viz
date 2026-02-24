#ifndef PACKETVIZ_IO_H
#define PACKETVIZ_IO_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

uint8_t *read_bytes(const char *path, long *size);
int write_bytes(const char *path, uint8_t *buffer, size_t n);

#endif
