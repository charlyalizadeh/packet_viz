#ifndef PACKETVIZ_ZIP_H
#define PACKETVIZ_ZIP_H

#include "io.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <zip.h>

uint8_t *zip_read_bytes(zip_t *zip, int index, long *size);
void unzip(const char *zippath, const char *out_dir);

#endif
