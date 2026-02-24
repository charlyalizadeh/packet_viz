#ifndef DOWNLOAD_H
#define DOWNLOAD_H

#include "../lib/ini.h"
#include "../lib/strmap.h"
#include "utils/zip.h"
#include <curl/curl.h>
#include <openssl/sha.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <zip.h>

int download_file(const char *url, const char *out, const char *username,
                  const char *password);
int download_and_check_SHA256(const char *url, const char *out,
                              const char *url_SHA256, const char *username,
                              const char *password);
int download_MaxMind();

#endif
